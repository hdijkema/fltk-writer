# ADR 083: Keep-with-next inside cell continuations

Decision: extend the existing headless row planner, retaining ParagraphLayout as
the only authored authority. The native Paragraph dialog/recovery already supports
these properties; no application-specific flags or widget are added.

Make or Reuse Open Source: reuse the existing Turjan/HarfBuzz/FriBidi shaping,
Cairo PDF/rendering and writer source geometry. A separate pagination engine
would require translating source/history/caret identities and does not solve this
bounded constraint more simply. The compact interval extension has no new dependency.

Feasible chains reserve all intermediate paragraphs plus the terminal paragraph's
minimum legal start. Oversized chains try local tails plus successor starts.
Overlapping barriers are built in linear time with difference counts. On a fresh
body, impossible links relax before keep-lines/widow preferences; whole-line
progress remains the final fallback. Header lookahead shares the placement rule.
A terminal link without a successor has no effect.

SDK patch 0.18.1 changes behavior with no new ABI or format. Writer 0.1.12 consumes
the same continuation geometry. Native two-view tests exercise edits/Undo in a
linked long paragraph; independent PDF tests distinguish linked/unlinked starts,
chain groups, two-line tails and impossible preference combinations.

Recursive nested/vertical-span flow, rotated/center-bottom cell continuations and
new live Word reference qualification remain separate unfinished work.
