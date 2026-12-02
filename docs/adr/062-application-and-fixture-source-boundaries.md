# ADR-062: Private application ownership and fixture implementation boundaries

Date: 2026-12-02. Status: implemented source cleanup, public SDKs unchanged.

Typelior main.cpp combined lifecycle/commands with roughly a thousand lines of UI
fixture probes. Font and Paragraph composition also grew together. This made
architecture review and focused future paragraph work harder than necessary.

Move Application's concrete ownership declaration into a private header, keep
normal startup/lifecycle in main.cpp, and put smoke/recovery fixture implementations
under tests/. The constructor's smoke flag is the single mode authority. Existing
diagnostic CLI behavior remains; qualified binaries still link the fixture methods.
Keep one concrete controller instead of adding a framework or generic command bus.

Separate paragraph_properties from the Font/router module and share only concrete
private modal/control helpers. All property drafts still publish through Turjan.
Make or Reuse Open Source: retain the existing application/native components;
this boundary cleanup introduces no third-party dependency or second model.

Source/installed/native regressions verify the unchanged ownership/cancellation
paths. A smaller production target, further command-carrier cleanup and incremental
engine layout caches remain explicit future work, not consequences of moving files.
See the [current architecture](../../../typelior/docs/ARCHITECTURE.md).
