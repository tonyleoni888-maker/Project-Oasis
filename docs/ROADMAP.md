# Project Oasis Roadmap

This roadmap is a sequence of verification gates, not a promise that untested features already work. Items move to **Done** only when their acceptance criteria are met.

## Phase 0 — Foundation and verification
**Status: In progress**

- [x] Create independent public repository.
- [x] Publish product scope and engineering principles.
- [x] Define Phase 0 work plan.
- [ ] Verify Geode SDK and Geometry Dash 2.2091 toolchain.
- [ ] Build and load a minimal mod in-game.
- [ ] Complete evidence-backed EdiTool 1.5 feature inventory.
- [ ] Document architecture, compatibility and quality gates.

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

- Search, filters and multi-selection.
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
