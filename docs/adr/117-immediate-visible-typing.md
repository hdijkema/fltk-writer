# ADR 117: Immediate canonical text and local layout publication

Status: accepted for the qualified Windows ordinary-input profile (2026-12-13).

The target from a text event through visible paint flush on the supplied large
input is p90 <10 ms, p99 <30 ms, p99.9 <50 ms and p99.99 <150 ms (agreed
2026-12-13; the first target was relaxed from p95 to p90). Changed line/page flow
stays in the main population; long paragraphs have a separate control. Loading
speed, a quick transaction or
background throughput alone does not establish this property. Physical keyboard
and display compositor delay remain outside the owned native measurement scope.

## Make or Reuse Open Source decision

Reuse standard C++ vectors/shared ownership, existing immutable paragraphs,
HarfBuzz shaping, the established paginator and Cairo/FLTK tile painting. A compact
SharedVector adapter avoids copying unmodified registers and page payloads. It is
not a new text engine or a persistent-container framework. Explicit foreign-state
admission and borrowed-reference contracts protect snapshot isolation.

A controlled private editor command validates its complete local write set while
general callbacks retain full graph validation. It reports the changed paragraph
to the layout session. The session may synchronously publish complete current
geometry when fresh ordinary shaping proves unchanged flow boundaries. Unsupported
dependencies retain full worker reflow. Ordinary one-column body/table changes
resume the established paginator at block-boundary checkpoints and reuse the exact
suffix only after physical page/y convergence. The public uncached paginator remains
the independent reference; no display-only fake text is introduced.

The writer shares unchanged page payloads and refreshes directly from the
owner-thread committed notification. Selection normalization repositions its
existing live range instead of registering another range during notification.
The observer connection expires with the view; shared views avoid timer latency.

Qualification must exercise top/middle/end input, actual text/deletion, wrapping,
shared views, history and cold equivalence. The shared roadmap and host QUALITY
own measured scope, remaining fallback latency and the final delivered evidence.


ParagraphRegistry shares standard 256-reference blocks between canonical
revisions. Ordinary typing copies only the root block references and the affected
block, retaining unchanged immutable paragraph objects (UTF-8, spans and styles).
Its iterators are random access, not contiguous. Structural insertion/erasure
remains linear. SharedVector separately shares metadata and derived page/line
payloads; no persisted data format changes. The current latency qualification targets the supplied
ordinary one-column body/table profile; fields, notes, lists and complex section
flow continue through the established worker path.


The first two completed 100,000-event host runs missed p95 despite passing the
three wider tail targets. Short runs are therefore not sufficient acceptance.
The remaining whole-registry reference copy is replaced by ParagraphRegistry:
standard vectors of shared 256-element arrays, one affected block per inline
write. This is a concrete reference registry, with structural rebuilds outside
the typing path, not a general persistent-container framework or dependency.
Individual line runs/carets/clusters also share unchanged values; exact retained
outline bounds avoid remeasuring unchanged page lines. Independent source,
history, cold-layout and narrow-strip raster controls remain required.


The accepted 100,000-event host run records p90 8.7902, p99 15.8599, p99.9
26.6370 and p99.99 48.7829 ms; 93.236% finish below 10 ms. P95 remains 10.9143
ms and does not satisfy the original stricter target. Source/frontier and final
uncached geometry pass. Keep the 256-logical-pixel tile implementation used by
that run; the later combined rendering experiment regressed and was reverted.
Global dependencies, structural paragraph commands and equally large unique prose
remain separate qualification work. QUALITY owns exact populations and evidence.
