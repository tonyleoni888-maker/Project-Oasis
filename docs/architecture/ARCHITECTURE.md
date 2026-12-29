# Project Oasis Architecture

**Status:** Initial boundaries; implementation details are intentionally deferred until the Geode baseline is verified.

## Architectural direction

The product is centered on an in-game Geode mod. A companion desktop application is optional and must not be required for core editor functionality.

## Proposed module boundaries

| Module | Responsibility | Phase |
|---|---|---|
| Geode bootstrap | Mod entry, lifecycle, version/capability checks | 1 |
| Core services | Logging, configuration, event routing, shared state | 1 |
| Editor integration | Safe interaction with Geometry Dash editor objects and lifecycle | 1–2 |
| UI shell | Main window, panels, tabs, layouts, command center | 2 |
| Selection and object services | Selection model, object inspection, batch operations | 2–3 |
| Search and inspector | Search, filters, saved queries, property editing | 3 |
| Trigger and group systems | Trigger graph, Ghost, group analysis and tools | 3 |
| Art tools | Trace, gradients, brushes, effects and deco | 4 |
| 3D and animation | Viewport, timeline, curves, Blender interchange | 5 |
| AI services | Optional providers, prompt workflows, generation and review | 6 |
| Asset and project services | Library, snapshots, backups and import/export | 3–7 |
| Companion app | External workflows and project management | 6 |

## Dependency rules

- Feature modules depend on narrow core/editor interfaces, not on one another's internal implementation.
- Game/editor object access is isolated behind editor integration services.
- Long-running work must not block the game/editor thread.
- Mutating operations must define undo/rollback behavior before being exposed.
- AI and online services are optional; editor core remains usable offline.
- Plugin code is untrusted. Permissions and safe-disable behavior are required; a true sandbox for arbitrary native code must not be claimed unless technically implemented and validated.

## 3D-to-2D boundary

Geometry Dash is a 2D game. Project Oasis may provide 3D authoring and animation workflows, but content must be projected, baked or otherwise converted into supported 2D Geometry Dash objects/assets. Arbitrary native 3D gameplay is not a supported assumption.

## Pending decisions

- Exact Geode SDK version and template.
- Supported hooks/APIs for GD 2.2091.
- UI framework and rendering constraints.
- Threading and editor lifecycle boundaries.
- Serialization and undo integration.
- Companion communication protocol, if needed.
