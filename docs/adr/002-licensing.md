# ADR-002: Explicit LGPL grants and dependency boundaries

Superseded for original project code on 2026-12-03 by the owner-approved
[LGPL-2.0-only WITH FLTK-exception grant](../LICENSING.md). The decision below is
retained as historical research; its independent dependency warnings still apply.

Status: new probe files use LGPL-3.0-or-later; final product licensing inventory
remains a release gate. Date: 2026-11-27.

Context: Hans prefers LGPL. The pre-existing LICENSE is an LGPL-2.1 text, without
an unambiguous per-file version grant for all future work. OpenDoc/Core are
Apache-2.0; WordCraft/craft-libs offer MIT OR Apache-2.0. AbiWord core headers say
GPL-2.0-or-later. Font/dictionary licenses are independent.

Decision: explicitly mark newly authored probe source LGPL-3.0-or-later. Do not
silently relicense the user's or third-party files. For a new LGPL wrapper combined
with Apache-2.0, prefer the LGPLv3-compatible path instead of assuming an LGPL2.1-only
grant is sufficient. Record each transitive license and NOTICE. The existing root
LICENSE text is retained pending final repository-wide version/grant decision.

Do not copy AbiWord GPL core into an LGPL-only engine. GPL-combined distribution
or obtaining different permission is a different option. Selecting WordCraft's MIT
option does not automatically cover every dependency or data asset.

Static linking Rust is technically preferred, but LGPL application/wrapper linkage
still needs the applicable source, notices and user relinking/modification route.
Ship the exact LGPL/GPL/Apache texts required by the eventual combination, build
instructions and complete relevant source, not just a GitHub link. The proof is not
a released SDK; its binary is not being published.

Primary references: [LGPL 3](https://www.gnu.org/licenses/lgpl-3.0.html),
[Apache 2](https://www.apache.org/licenses/LICENSE-2.0),
[Apache's compatibility explanation](https://www.apache.org/licenses/GPL-compatibility.html),
[FSF license compatibility](https://www.gnu.org/licenses/license-list.html), and
the pinned engine license/header files in the source audit. Exact distribution
obligations require a review of the final build, not a root-license guess.

Revisit before adding a dependency, changing version or distributing linked code.
