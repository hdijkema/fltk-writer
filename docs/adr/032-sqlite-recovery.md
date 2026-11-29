# ADR-032: Host-owned SQLite recovery with coherent payloads

Status: Accepted for Typelior's initial local working document, 2026-11-29.

## Make or Reuse Open Source analysis

Reuse unmodified SQLite 3.54.1 rather than implement transactions, WAL recovery,
filesystem locking or atomic multi-record publication. It is independently
buildable from one public-domain amalgamation with no external service or paid
feature. Dynamic extension loading is omitted; the application links it statically.
The official archive SHA3 and compiled input SHA256 values are pinned in
Typelior/cmake/sqlite-source.json. Provisioning is explicit; ordinary CMake does
not download source. No Anathrion encrypted SQLite source or user database is reused.

The existing canonical model has no checkpoint interchange codec. DOCX is not yet
implemented and its future profile will not necessarily retain every current
identity/topology/frontier field. Develop a compact explicit host payload codec;
using a generic JSON/CBOR library would still require this complete field mapping
and add a dependency without removing the model/version/validation decisions.
Do not persist raw C++ object memory. The codec is bounded, versioned and wholly
application-owned; it is not proposed as a public word-processing interchange format.

An unkeyed FNV-1a checksum detects accidental payload corruption. It provides no
authenticity or encryption claim. Security/encryption belongs to the host storage
policy; Typelior's local preview store is plaintext. Clinical ZC4 compatibility and
encryption remain separate Anathrion responsibilities.

## Architecture and failure behavior

Capture one immutable snapshot/frontier on the owner thread; serialize on one
joined worker with a coalesced pending slot. Use a head-sequence comparison and
transaction to reject stale concurrent writers. Report saved revisions only after
COMMIT. Retain recent full checkpoints; prune in a separate later transaction.
On load validate checksum, field bounds and complete engine import before use.
Fallback to an older valid record is explicitly reported, never silently hidden.

One local working document is recovered at normal startup; secondary native windows
share its document/store. This does not provide DOCX save-as, multiple persistent
documents, encrypted storage or portable WAL backup. Tests exercise process-level
uncommitted writer exit and actual application restart. Hardware power loss and
storage-fault injection remain unqualified. See Typelior/docs/RECOVERY.md.
