# Project Oasis Roadmap

This roadmap is a sequence of verification gates, not a promise that untested features already work. Items move to **Done** only when their acceptance criteria are met.

## Phase 0 — Foundation and verification
**Status: CI foundation passed; local in-game verification remains open.**

- [x] Create independent public repository.
- [x] Publish product scope and engineering principles.
- [x] Define Phase 0 work plan.
- [x] Add initial Geode manifest, CMake project and MenuLayer hook.
- [x] Add OASIS main-menu launch button.
- [x] Add an EditorUI launch button for opening the control center while editing.
- [x] Add six interactive control-center tabs: Overview, Editor, Art, 3D / AI, Groups, Analyze.
- [x] Read the open level's total object count.
- [x] Read the current selected-object count, including single-object selection.
- [x] Calculate selected/unselected counts and a rounded one-decimal selection percentage with bounds validation.
- [x] Count trigger objects using the verified Geometry Dash 2.2091 GameObject binding.
- [x] Read `EffectGameObject::m_targetGroupID` through a safe type check and resolve configured positive target-group references against the regular group snapshot.
- [x] Report configured references whose target group is missing; keep the analysis read-only.
- [x] Count unique regular group IDs, grouped/ungrouped objects, and regular group memberships from the 2.2091 GameObject group array.
- [x] Add a read-only Group Inspector tab with deterministic group-ID ordering and per-group object counts.
- [x] Show up to eight current editor object-slot indices per group, with overflow count; document that these are snapshot positions, not persistent object IDs.
- [x] Add tested reverse lookup from object slot to group IDs and per-group detail pagination with safe missing-group and page-boundary handling.
- [x] Implement clickable group selectors that scan live editor objects and replace selection only after finding current members; build and in-game verification remain open.
- [x] Add a pure read-only diagnostics model for invalid slots, invalid group IDs, duplicate assignments and single-member groups.
- [x] Add standalone tests for the group diagnostics model and include them in CI.
- [x] Document that single-member groups are review candidates, not automatically corrupt or safe to delete.
- [x] Add a pure read-only Level Analyzer model that aggregates verified group diagnostics and unresolved configured trigger targets into error/warning/info findings.
- [x] Show exact trigger-slot and missing target-group references in Analyzer findings, with bounded detail output and regression tests.
- [x] Add standalone regression tests for the Level Analyzer and include them in CI.
- [x] Expose the Level Analyzer as a dedicated read-only ANALYZE tab in the control center.
- [x] Add severity filters, paginated findings, and manual read-only refresh.
- [x] Add overflow-safe Level Analyzer page ranges with empty, zero-size, clamped-page and maximum-size regression coverage.
- [x] Keep total error, warning and info counts visible on every filtered Analyzer page, including filters with no findings; cover summaries, newline formatting and zero-page-size fallback in regression tests.
- [x] Verify Analyzer severity totals against issue counts for ALL, ERRORS, WARNINGS and INFO filters.
- [x] Make Group Inspector page-count arithmetic overflow-safe and cap the display count to the supported integer range.
- [x] Make Group Detail member pagination overflow-safe and cover maximum-size boundaries in regression tests.
- [x] Make Group Inspector and Trigger Inspector page-range arithmetic overflow-safe for oversized page sizes and maximum-size result counts; add regression tests.
- [x] Add a live read-only Object Inspector for the current editor selection, with manual refresh and one-object pagination.
- [x] Add a tested overflow-safe Object Inspector page-range helper with empty, negative, oversized and zero-page-size coverage.
- [x] Add a read-only multi-selection summary with unique/common regular groups, trigger count, invalid group IDs and configured target groups; cover empty and shared-group cases.
- [x] Add a pure read-only snapshot-diff model for selection slots, object type, regular-group membership and exposed trigger targets; test additions, removals, edits and unchanged snapshots. Slot indices are explicitly documented as transient, not persistent object identities.
- [x] Wire snapshot comparison into the Editor inspector: refresh keeps the preceding selection snapshot and displays the read-only diff on the next refresh, including concrete added/removed group IDs and exposed target-group transitions; comparison is explicitly limited to transient editor slots.
- [x] Add a read-only undo/redo history count to the Editor page.
- [x] Run all six standalone C++ test groups in GitHub Actions.
- [x] Add a pure C++ read-only object search/filter model with object-type, regular-group, text-query and result-pagination support.
- [x] Add regression tests for object search, combined filters, case-insensitive matching, empty results and page boundaries.
- [x] Add a shared, tested safe search-page range helper and use it for the in-game multi-selection action (empty, negative, oversized and zero-page-size cases).
- [x] Make Object Search page-count and page-end arithmetic overflow-safe; cover maximum-size counts and oversized page sizes in regression tests.
- [x] Verify all six standalone test groups and the Windows Geode build in GitHub Actions (run 52959637885).
- [x] Integrate the tested object search/filter model into the in-game Editor UI (text query, object-type filter, regular-group filter and paginated results; runtime layout verification remains open).
- [x] Refresh the Object Inspector immediately after group and trigger selection actions so the displayed selection and undo/redo snapshot stay synchronized (Page model tests and Windows Geode build passed in GitHub Actions; in-game verification remains open).
- [x] Compile the Windows Geode mod in GitHub Actions and produce the `geode-build-win` artifact.
- [ ] Install the produced package and load it in Geometry Dash 2.2091; verify both launch buttons, all tabs, snapshot values and layout.
- [ ] Verify Analyzer filters, pagination, refresh, Object Search controls and Object Inspector behavior in-game.
- [x] Map the documented 2.2091 undo/redo arrays, command enum, UndoObject snapshots, and selected native registration paths.
- [x] Inspect the inline native `onAssignNewGroupID` path and verify that `replaceGroupID` is declaration/binary-mapped only in the inspected bindings.
- [x] Inspect the Windows inline `SetGroupIDLayer::addGroupID` and `removeGroupID` paths; document that neither visible body registers an UndoObject, while popup transaction behavior remains unknown.
- [ ] Trace the complete native group-edit/replace path and prove undo/redo restoration before enabling any group or batch-property writes.
- [ ] Add severity filters and paginated issue details after verifying text layout in-game.
- [ ] Complete evidence-backed EdiTool 1.5 feature inventory.

## Phase 1 — Minimal stable Geode core
**Status: Not started**

- Establish a reproducible build.
- Implement a safe mod entry point and lifecycle.
- Add a minimal in-game diagnostic/status surface.
- Add logging, configuration and error handling.
- Verify install, load, disable and clean restart.

## Phase 2 — Editor foundation and EdiTool continuity
**Status: Not started**

- Implement the verified EdiTool 1.5 feature set in priority order.
- Establish shared selection, object access, undo and UI services.
- Add command center, panels, keybinds and workspace persistence.
- Add automated regression coverage for each migrated feature.

## Phase 3 — Advanced editing and analysis
**Status: Not started**

- [x] Integrate object search and filters into the in-game Editor UI, including safe multi-selection of the current result page.
- Inspector and batch operations.
- Group manager, X-Ray Loupe and Trigger Ghost.
- Trigger visualization, analysis and debugging.
- Level analyzer and project history.

## Phase 4 — Art and visual creation tools
**Status: Not started**

- Image Trace.
- Gradient editor and precision controls.
- Brush Dynamics.
- Deco/effect studio and asset library.

## Phase 5 — 3D, animation and Blender pipeline
**Status: Not started**

- 3D viewport and scene tools.
- Animation timeline and curve editing.
- Blender interchange.
- Reliable projection/baking into supported Geometry Dash 2D content.

## Phase 6 — Optional AI Art Agent and companion
**Status: Not started**

- Optional AI providers and local model integration.
- Text/image-guided analysis and generation.
- Preview, user approval, placement and undo.
- Companion desktop workflows where they add real value.

## Phase 7 — Ecosystem and release hardening
**Status: Not started**

- Plugin trust and permission model.
- Community assets and security review.
- Localization, tutorials and update/rollback workflows.
- Performance, compatibility and regression qualification.
- Version 1.0 release only after all designated core systems meet their acceptance criteria.

## Reporting rules

Each completed item must link to implementation and tests. Known bugs, unsupported environments and blocked work must be recorded openly. A UI mockup does not count as a working feature.
