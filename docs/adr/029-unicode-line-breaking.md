# ADR-029: reuse libunibreak with an explicit Unicode 17 line profile

Status: accepted for initial basic layout, 2026-11-28. This extends the explicit
data-profile policy in ADR-025; it does not relabel Unicode 17 rules as Unicode 18.

## Make or Reuse Open Source analysis

Reuse libunibreak's full-context UAX14 pass rather than handwrite break rules or use
pairwise character guesses. A full ICU deployment would bring broader facilities
and data than this initial function needs. Select 8.0.1 (not 8.0), commit
`ff24f284a567a006c183b3507b6c650d6ec68b94`, with upstream fixes for quotation/
decimal and incomplete-input behavior. License: zlib/libpng-style plus Unicode data
terms. See the [source screening](../research/text-boundary-candidates.md).

Upstream has no CMake package. A small explicit standalone recipe compiles its
unmodified sources and exports UniBreak::unibreak; normal builds never fetch or
provision it. The upstream suite passes **6/6**, including all 19,338 line cases,
1,944 word cases, 766 grapheme cases and additional/incomplete-input regressions.
The component uses only line breaking; utf8proc still owns grapheme navigation.

## Data-version decision and consequences

The selected line rules/data are Unicode **17.0.0**; core graphemes, HarfBuzz and
FriBidi use **18.0.0**. LayoutResult.profile names this combination explicitly.
Qualified fixtures use established Latin/Hebrew characters. No complete latest-
Unicode or newly assigned-script behavior is claimed by this profile. A future
Unicode 18 line upgrade needs actual rule/data/conformance qualification and an
updated profile/goldens, preferably delivered upstream rather than a silent fork.

This is a bounded profile choice rather than blocking all basic line flow on an
unqualified data update. Original text is preserved. Unicode opportunities are
intersected with grapheme boundaries, and final line candidates are reshaped.
Emergency breaking advances by whole graphemes with explicit overflow diagnostics;
it does not replace UAX14. Dutch hyphenation, optimal paragraph breaking and advanced
typographic rules remain separate phase 5 facilities.

Source/data hashes and build/test scope are recorded in
[Typelior's manifest](../../../typelior/tests/layout/source-manifest.json). Only
the optional layout target uses this library; core/view/shaping-only consumers do
not discover it. No upstream source modification or permanent fork is needed.
