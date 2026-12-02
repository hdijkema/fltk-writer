# ADR-058: Canonical book character typography and native Advanced controls

Date: 2026-12-02. Status: implemented; current evidence in Typelior QUALITY.

Book editing needs expanded/condensed character spacing, horizontal scale,
manual raise/lower and a kerning size threshold. A preview-only or widget-local
implementation would make wrapping, carets, printing and recovery disagree.

Make or Reuse Open Source: extend the existing compact C++ canonical model, reuse
HarfBuzz native shaping/features and FreeType/Cairo exact font resources/matrices.
Compose the dialog from existing FLTK tabs, choices and editable inputs. No new
document engine, language runtime, commercial component or custom widget framework
is justified by these additions. Existing dependency licenses remain unchanged.

Append independent optional properties to inherited/direct/mixed character
contracts. Keep font_default kerning to preserve legacy rendering, alongside off
and nominal-size threshold. Preserve explicit zero/default overrides. Share physical
geometry through wrap/caret/selection/ink/PDF; keep all host storage outside core.
SDK 0.6 requires rebuilding static clients. Conditional host payload v7 appends
the fields while retaining exact earlier encodings and the unchanged SQLite schema.

Tracking is distance between shaped clusters, after horizontal scaling. Disable
optional ligatures for independently spaced text, preserve required joining/marks,
bridge visible run boundaries, omit terminal line gaps and clamp negative cluster
advance at zero. This explicit initial policy is independently tested but has no
Word-parity claim. Cross-paint kerning and advanced OpenType remain open.

The shared private Font draft gains a functional Advanced tab with scale presets,
signed spacing/position controls, kerning policy/threshold and canonical preview.
Selection means keep, definitions mean inherit; Reset and both cancellation levels
retain the original ownership/publication contract. Native tests exercise accepted
values and Cancel in both themes; headless tests cover inheritance, mixed selection,
pending typing, history and malformed/legacy recovery. Poppler checks actual PDF
fonts, Unicode, horizontal matrices and ink. Existing user Word sessions are never
attached to or closed; new Word typography capture is pending.

The next ordered package is the Paragraph dialog, starting from shared direct/style
drafts and preview. Missing line-spacing and text-flow engine semantics precede
enabling those controls.

Primary implementation references: [HarfBuzz features](https://harfbuzz.github.io/shaping-opentype-features.html),
[OOXML spacing](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.spacing),
[OOXML position](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.position),
[OOXML kerning](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.kern).
OOXML informs authored dimensions; it does not prove equivalent Word layout.

See [engine contract](../../../../turjan-docengine/docs/BOOK-TYPOGRAPHY.md) and
[host evidence](../../../typelior/docs/QUALITY.md).
