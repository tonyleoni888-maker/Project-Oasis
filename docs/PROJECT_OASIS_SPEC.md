# Project Oasis — Product & Technical Specification

**Status:** Phase 0 planning baseline  
**Product:** Project Oasis  
**Purpose:** A feature-expanded successor to EdiTool 1.5 for Geometry Dash.

## Product direction

Project Oasis is not a generic editor that merely resembles EdiTool. It is intended to carry forward the EdiTool 1.5 feature set and extend it substantially. Existing features must be inventoried and verified before implementation. No proprietary EdiTool source code is assumed to be available or copied.

## Core decisions

- Primary target: Geometry Dash 2.2091 first.
- Older Geometry Dash 2.2081 compatibility is a later target.
- Windows first; Linux and Android are later platform targets subject to actual Geode/GD support and testing.
- Primary integration: a Geode mod that works inside the Geometry Dash editor.
- Optional companion desktop application for workflows that are better outside the game; the mod must remain useful without it.
- Public GitHub development; MIT license for original Project Oasis code.
- Existing `tonyleoni888-maker/geode-mod` repository must remain untouched.
- Modular architecture; C++ for the Geode core, TypeScript for suitable companion UI, Python for selected tooling/Blender/AI workflows.
- Stability and performance have equal priority.
- Every advertised feature must be real, tested, and documented. No fake controls or falsely marked complete features.

## Feature scope

### EdiTool 1.5 continuity

Preserve and improve the complete EdiTool 1.5 feature set. Phase 0 must create a verified feature inventory from reliable documentation, user-provided references, and any source material the user explicitly supplies. Do not assume that a feature list found online is complete.

### Editor and workflow systems

- Advanced search and filtering, multi-selection, saved queries.
- Full object inspector, batch editing, presets, comparison and reset.
- Trigger workspace with graph/relationship visualization, debugging, analysis and automation.
- Group manager for users, orphans, cleanup, links and batch operations.
- Trigger Ghost with activation and effect visualization.
- X-Ray Loupe with object, layer, group, color and trigger information.
- Undo/redo history, named snapshots, comparison, safe experiment copies.
- Level workspace with hierarchy, layers, trigger graph, analysis and preview.
- Command center, customizable panels, layouts, keybind profiles and themes.

### Art and visual tools

- Image Trace with contours, color/layer detection, manual refinement and optimization.
- Gradient editor with multiple gradient types, stops, animation and live preview.
- Glass-style precision sliders and editable UI themes.
- Brush Dynamics with size, rotation, spacing, scatter, randomness, patterns and presets.
- Deco/effect studio with layers, materials, animation and reusable presets.
- Asset library with categories, tags, favorites, imports, previews and future community assets.

### 3D and animation

- Native 3D viewport with axes, grid, transforms, cameras, materials, lighting and animation.
- Blender integration for model/material/animation interchange.
- Animation timeline with tracks, keyframes, curves, trigger synchronization and preview.
- Geometry Dash is a 2D game: 3D scenes must be converted through defined projection/baking/export workflows into supported 2D GD content. Do not claim arbitrary native 3D gameplay inside GD.

### AI Art Agent

- Text and image-reference workflows.
- Analyze existing level context, plan, generate, preview, place and iterate.
- Undoable changes and user-controlled application.
- Optional local models, free online services when available, and optional user-provided API connections.
- Normal editor functionality must not depend on AI availability or a required API key.
- Cloud model availability and free quotas are not guaranteed.

### Platform and ecosystem

- Optional companion application.
- Plugin/module extension system with permissions, trust warnings, validation and safe disable.
- Community library for plugins, themes, presets and templates, with security review and optional online features.
- Export supported level/project formats, images, animation data, assets, presets and backups where technically valid.
- Interactive tutorials and multilingual UI, initially English and German.
- Update center with compatibility checks, changelog, download and rollback where supported.

## Engineering principles

1. Inspect and verify before changing.
2. Keep Project Oasis separate from all existing repositories, especially `geode-mod`.
3. Build in small independently testable phases.
4. Use test-first development where practical: add a failing test, confirm failure, implement, then confirm pass.
5. Test in the real Geometry Dash editor in addition to unit/integration tests.
6. Treat compatibility, memory, large-level performance, undo safety and crash recovery as first-class concerns.
7. Document feature support by platform and GD version; never imply untested compatibility.
8. Keep third-party licenses and notices; MIT applies only to original Project Oasis code.

## Phase 0 exit criteria

- A new, separate Project Oasis repository is available.
- Geode/GD 2.2091 build environment and SDK compatibility are verified.
- A clean minimal Geode mod can build and load in the target game.
- Existing EdiTool 1.5 features have a traceable inventory and reference status.
- A technical architecture and module boundaries are documented.
- CI can build the minimal project and run available automated checks.
- No changes have been made to `geode-mod`.
