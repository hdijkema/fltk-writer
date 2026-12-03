# SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
"""Synthetic, single-threaded source-audit companion. Uses the real shared ABI."""
import argparse
import ctypes as c
import hashlib
import json
import os
import statistics
import time
from pathlib import Path


def memory_counters():
    """Record this process, including Python; never label this engine-only memory."""
    if os.name != "nt":
        return None
    class Counters(c.Structure):
        _fields_ = [("cb", c.c_ulong), ("faults", c.c_ulong)] + [
            (name, c.c_size_t) for name in ["peak_working_set", "working_set",
            "peak_paged_pool", "paged_pool", "peak_nonpaged_pool", "nonpaged_pool",
            "pagefile", "peak_pagefile", "private_bytes"]]
    counters = Counters()
    counters.cb = c.sizeof(counters)
    kernel = c.WinDLL("kernel32", use_last_error=True)
    kernel.GetCurrentProcess.restype = c.c_void_p
    psapi = c.WinDLL("psapi", use_last_error=True)
    psapi.GetProcessMemoryInfo.argtypes = [c.c_void_p, c.POINTER(Counters), c.c_ulong]
    if not psapi.GetProcessMemoryInfo(kernel.GetCurrentProcess(), c.byref(counters), counters.cb):
        raise c.WinError(c.get_last_error())
    return {key: getattr(counters, key) for key in ["working_set", "peak_working_set", "private_bytes"]}


def load_abi(path):
    """Declare pointer/length types before calling the native library."""
    lib = c.CDLL(str(path.resolve()))
    signatures = {
        "opendoc_from_spec": ([c.c_char_p], c.c_void_p),
        "opendoc_open": ([c.c_void_p, c.c_size_t, c.c_char_p], c.c_void_p),
        "opendoc_call": ([c.c_void_p, c.c_char_p, c.c_char_p], c.c_void_p),
        "opendoc_save": ([c.c_void_p, c.c_char_p, c.c_char_p], c.c_void_p),
        "opendoc_last_error": ([], c.c_void_p),
        "opendoc_buffer_data": ([c.c_void_p], c.c_void_p),
        "opendoc_buffer_len": ([c.c_void_p], c.c_size_t),
        "opendoc_buffer_free": ([c.c_void_p], None),
        "opendoc_free": ([c.c_void_p], None),
    }
    for name, (args, result) in signatures.items():
        fn = getattr(lib, name)
        fn.argtypes = args
        fn.restype = result
    return lib


def take(lib, pointer):
    """Copy a Rust-owned buffer and always release it through Rust."""
    if not pointer:
        error = lib.opendoc_last_error()
        message = take(lib, error).decode() if error else "No diagnostic"
        raise RuntimeError(message)
    try:
        return c.string_at(lib.opendoc_buffer_data(pointer), lib.opendoc_buffer_len(pointer))
    finally:
        lib.opendoc_buffer_free(pointer)


def call(lib, doc, method, arg=None):
    payload = json.dumps(arg, ensure_ascii=False).encode() if arg is not None else None
    return json.loads(take(lib, lib.opendoc_call(doc, method.encode(), payload)))


def create(lib, paragraphs):
    payload = json.dumps({"sections": [{"children": paragraphs}]}).encode()
    doc = lib.opendoc_from_spec(payload)
    if not doc:
        raise RuntimeError(take(lib, lib.opendoc_last_error()).decode())
    return doc


def functional(lib, folder):
    """Check edit inverses, batch rollback, review data and semantic DOCX reopen."""
    doc = create(lib, [{"type": "paragraph", "text": "Synthetic café probe"}])
    reopened = None
    try:
        before = call(lib, doc, "text")
        body = call(lib, doc, "body")
        (folder / "body.json").write_text(json.dumps(body, indent=2), encoding="utf-8")
        paragraph = body[0]["id"]
        edit = call(lib, doc, "edit", [{"op": "insertText", "paragraph": paragraph, "offset": 0, "text": "X"}])
        assert call(lib, doc, "text") != before
        redo = call(lib, doc, "undo", {"undo": edit["undo"]})
        assert call(lib, doc, "text") == before
        call(lib, doc, "undo", {"undo": redo})
        assert call(lib, doc, "text") != before
        changed = call(lib, doc, "text")
        try:
            call(lib, doc, "edit", [{"op": "insertText", "paragraph": paragraph, "offset": 0, "text": "ROLLBACK"},
                                    {"op": "deleteBlock", "id": "nonexistent"}])
        except RuntimeError:
            pass
        else:
            raise AssertionError("Invalid batch unexpectedly accepted")
        assert call(lib, doc, "text") == changed
        call(lib, doc, "edit", [{"op": "addComment", "paragraph": paragraph, "start": 0, "end": 1, "text": "Review probe"},
                                {"op": "suggestInsert", "paragraph": paragraph, "offset": 0, "text": "Proposed "}])
        comments = call(lib, doc, "comments")
        revisions = call(lib, doc, "revisions")
        assert len(comments) == 1 and len(revisions) >= 1
        docx = take(lib, lib.opendoc_save(doc, b"docx", b"semantic"))
        (folder / "review.docx").write_bytes(docx)
        (folder / "review-save-report.json").write_text(json.dumps(call(lib, doc, "lastSaveReport"), indent=2), encoding="utf-8")
        storage = c.create_string_buffer(docx)
        reopened = lib.opendoc_open(storage, len(docx), None)
        assert reopened
        assert call(lib, reopened, "text") == call(lib, doc, "text")
        assert len(call(lib, reopened, "comments")) == len(comments)
        assert len(call(lib, reopened, "revisions")) == len(revisions)
        # Exact save of an unchanged same-format source is a separate guarantee.
        exact = take(lib, lib.opendoc_save(reopened, b"docx", b"exact"))
        assert exact == docx
        return {"undo_redo": True, "batch_rollback": True, "comments_roundtrip": True,
                "revision_roundtrip": True, "unchanged_exact_bytes": True,
                "docx_sha256": hashlib.sha256(docx).hexdigest()}
    finally:
        if reopened:
            lib.opendoc_free(reopened)
        lib.opendoc_free(doc)


def measure(lib, count):
    """Measure full SDK relayout after a local edit; report raw samples too."""
    paras = [{"type": "paragraph", "text": f"Paragraph {i}: " + "synthetic document text " * 12} for i in range(count)]
    start = time.perf_counter()
    doc = create(lib, paras)
    created_ms = (time.perf_counter() - start) * 1000
    try:
        start = time.perf_counter()
        pages = call(lib, doc, "pageCount")
        first_ms = (time.perf_counter() - start) * 1000
        paragraph = call(lib, doc, "body")[0]["id"]
        samples = []
        for _ in range(3):
            start = time.perf_counter()
            call(lib, doc, "edit", [{"op": "insertText", "paragraph": paragraph, "offset": 0, "text": "x"}])
            call(lib, doc, "pageCount")
            samples.append((time.perf_counter() - start) * 1000)
        return {"paragraphs": count, "pages": pages, "create_ms": created_ms,
                "first_layout_ms": first_ms, "edit_and_layout_ms": samples,
                "edit_and_layout_median_ms": statistics.median(samples),
                "process_memory_bytes": memory_counters()}
    finally:
        lib.opendoc_free(doc)


def main():
    args = argparse.ArgumentParser()
    args.add_argument("library", type=Path)
    args.add_argument("output", type=Path)
    args.add_argument("--sizes", type=int, nargs="+", default=[10, 100, 1000])
    options = args.parse_args()
    options.output.mkdir(parents=True, exist_ok=True)
    baseline = memory_counters()
    lib = load_abi(options.library)
    result = {"functional": functional(lib, options.output),
              "timings": [measure(lib, n) for n in options.sizes],
              "process_memory_before_library": baseline}
    (options.output / "abi-results.json").write_text(json.dumps(result, indent=2), encoding="utf-8")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
