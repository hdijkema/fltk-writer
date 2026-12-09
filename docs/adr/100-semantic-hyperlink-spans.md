# ADR 100: semantic hyperlink spans and host-owned navigation

Status: accepted. Make or Reuse Open Source. Date: 2026-12-09.

## Decision

Reuse canonical paragraph COW text/style primitives and the existing scalar-byte
projection pattern. HyperlinkSpan is owned half-open range/target/tooltip data,
independent of visible formatting. This avoids artificial user bookmarks, an
additional mutable range registry or coupling targets to font style. Insert,
erase, case conversion, split/join and structural ownership use the same paragraph
history. Small concrete projection helpers are sufficient; no external dependency
or annotation framework is justified. IDs remain the stable paragraph identities;
link segmentation is coalesced value data, like character spans.

DOCX resolves external hyperlink relationships as opaque URI data and internal
anchors as #name; nothing fetches or launches a target. Styled/bookmarked XML
segments retain text/format and coalesce equal semantic spans. External relationship
IDs are generated per export; source packages without links keep their bytes.
Recovery adds conditional v24, preserving prior profiles when no links exist.

Writer 0.6/engine 0.24 identify rebuilt public paragraph ABI. Generic content
context and Ctrl-click activation are callbacks: another FLTK host can replace
menus and URL policy. Typelior owns Ctrl+K drafts, explicit unlink/open/copy actions,
translations and allowed navigation schemes. No launch occurs on import or paint.

## Evidence and limits

Core tests cover UTF-8, range bounds, no-ops, history, text projections and recovery.
Independent ZIP/XML tests cover external mailto, internal anchors and malformed
relationships; native tests use mock activation and isolated input. The supplied
local evaluation target remains blocked on numbering, ligatures, endnote and
header/inline pictures. Its complete gate is in the single Typelior ROADMAP.
General multi-paragraph link creation, rich clipboard and PDF link annotations
remain open. Complex nested/navigation-frame hyperlinks are explicitly outside
the admitted profile, never silently described as preserved.

Reference: [Microsoft hyperlink schema](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.linq.w.hyperlink?view=openxml-3.0.1).
