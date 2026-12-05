# 079: Keep fitting tables together

Status: implemented native profile, 2026-12-05; qualification recorded in Typelior.

## Make or Reuse Open Source

Reuse existing Turjan band measurement, pagination/lookahead, immutable properties
and Cairo output. A boolean in the existing TableProperties contract is sufficient;
no new layout dependency or UI framework is needed. The option is conditional on
physical feasibility, rather than a hard no-break constraint that cannot terminate
for oversized tables. Retain normal headers and row-band behavior in that case.

## Keep a fitting table together (SDK 0.17)

`TableProperties::keep_together` defaults to false. The existing validated
`Edit::set_table_properties` authors the option in one history step; equal values
are no-ops. Splits inherit it, join requires matching properties. Canonical layout
measures all intact bands. If their total fits one page body but not the remaining
space, move the whole table to the next page. If it is taller than the body,
ordinary band pagination and repeated headers remain active. Keep-with-next
paragraph lookahead reserves the whole table only when that complete group is
feasible; oversized groups fall back to the existing minimum-fragment policy.

Nested tables remain inside their parent intact band. This does not implement
splitting an oversized row or floating placement. Typelior's Table page owns the
private checkbox/preflight, writer owns no new state. Conditional v19 appends the
complete unique table-ID/boolean set to complete v18; false defaults retain exact
older encodings and the SQLite schema is unchanged. Rebuild static SDK clients.
Host tests exercise fitting/oversized tables, repeated headers, chained
introductions, history/split/join, private drafts and isolated recovery.

Qualification: source/installed host 33/33 each, layout/PDF 25/25, viewport 5/5
and installed core 1/1. Actual PDF extraction, source property history and isolated
v19 reopening are checked. Split-row/floating/OS-input/Word parity remain open.
