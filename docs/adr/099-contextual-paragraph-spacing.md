# ADR 099: contextual paragraph spacing belongs to canonical layout

Status: accepted. Make or Reuse Open Source. Date: 2026-12-09.

## Problem and decision

Supplied DOCX files contain w:contextualSpacing. Dropping the element loses layout
semantics; setting before/after amounts to zero destroys authored values and
inheritance. A UI-only suppression would disagree with PDF and pagination.

Reuse existing optional style properties, canonical story order, history, retained
line geometry and DOCX on/off mapping. Add one bool to resolved ParagraphLayout
and one optional bool to definitions. A compact private layout helper derives
story-local effective spacing, reused by body/cell/rotated/keep measurements.
Fragment units retain measured values so row pagination cannot restore suppressed
spacing. No additional library or framework is justified for this small arithmetic
rule. Existing open-source XML/shaping/rendering dependencies remain unchanged.

At a same-style contextual boundary, use max(previous.after,current.before),
subtract each enabled contribution and clamp to zero. A one-sided 200/240-twip
case leaves 40 twips. Same nonzero style identity matters; direct appearance
changes do not change it. Legacy unlinked paragraphs compare names. Separate
stories/cells and an intervening table are not adjacent paragraphs. Untouched
noncontextual boundaries retain the existing basic additive profile, whose global
Word spacing refinement remains separate.

Source: [Microsoft ISO 29500 excerpt](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.contextualspacing?view=openxml-3.0.1).
The legacy [allowSpaceOfSameStyleInTable switch](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.allowspaceofsamestyleintable?view=openxml-3.0.1)
reverses cell behavior; enabled input stays explicitly unsupported until modeled.

## Consequences and verification

Engine 0.23/writer 0.5 signal an aggregate ABI rebuild. Host conditional recovery
v23 stores complete flags and optional true/false definitions; old documents keep
their prior byte profile. Old binaries reject v23 explicitly. A shared tri-state
Paragraph checkbox uses the same direct/style command boundary and Dutch labels.

Synthetic installed geometry/DOCX tests cover one/both sides, explicit false,
identity, rotation, cells and keep lookahead. Host tests cover inheritance, mixed
queries, history, recovery and actual dialog acceptance. Detailed qualification
and private corpus results belong in Typelior QUALITY, with remaining gates in
its single ROADMAP. This decision does not claim global Word layout parity.
