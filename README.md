# Project Oasis

**The Ultimate Geometry Dash Editor Extension — Beyond the Editor.**

Project Oasis is a feature-expanded successor to EdiTool 1.5. Its purpose is to preserve and improve the EdiTool 1.5 feature set while adding a broader professional editor toolkit, advanced workflows, 3D/animation pipelines, and optional AI assistance.

> **Current status: early source foundation; latest Windows build verified in CI.** The main-menu and editor launch buttons, six-tab control center, read-only level snapshot, Group Inspector and diagnostics, trigger inspection and configured target-group analysis, Level Analyzer with filters/pagination/refresh, live read-only Object Inspector, read-only native undo/redo history counts, and a tested pure C++ object search/filter model are implemented. The latest CI run passed all five standalone C++ test groups and the Windows Geode build, and produced the `geode-build-win` artifact containing `elizium.project-oasis.geode`. Native group add/remove paths have been investigated: the visible inline methods do not register an UndoObject, while key replacement and popup transaction behavior remain unverified. Group/property writes therefore remain disabled. In-game behavior, layout, and runtime undo/redo behavior have not yet been verified.

## Project principles

- EdiTool 1.5 continuity is a core requirement, not an optional inspiration.
- Geometry Dash 2.2091 is the first target; older versions are considered after the baseline.
- Windows first. Linux and Android support depend on verified Geode and game support.
- The in-game Geode mod must remain useful without the optional desktop companion or AI.
- Stability and performance have equal priority.
- Every advertised feature must be implemented, tested, and documented. No fake controls.
- Project Oasis is independent. The existing `tonyleoni888-maker/geode-mod` repository is not a base or write target.

## Current source

- `src/main.cpp`: main-menu launch button.
- `src/editor/EditorUIHook.cpp`: editor launch button, object/selection retrieval, trigger classification, safe `EffectGameObject` type checks, configured target-group extraction, regular group membership scan (including invalid IDs for diagnostics), and editor context hand-off for live group selection.
- `src/inspector/ObjectInspectorModel.hpp`: deterministic read-only selected-object records, regular group memberships, trigger target details, and pagination.
- `src/inspector/ObjectSearchModel.hpp`: tested, read-only case-insensitive object-slot/type/group/trigger-target search, object-type and group filters, and bounded result pagination. This is currently a tested model only; the in-game search controls and editor integration are not implemented yet.
- `src/inspector/UndoHistoryModel.hpp`: tested read-only formatting of native undo/redo stack availability and entry counts.
- `src/ui/OasisPopup.cpp`: interactive Overview / Editor / Art / 3D & AI / Groups control center.
- `src/ui/OasisPageModel.hpp`: page content, validated level snapshot analysis, deterministic group aggregation, trigger-slot pagination, and configured target-group reference analysis.
- `src/ui/GroupDiagnostics.hpp`: non-destructive diagnostics for invalid slots, invalid group IDs, duplicate assignments, and single-member groups.
- `src/analysis/LevelAnalyzer.hpp`: deterministic severity aggregation, severity filtering, and paginated read-only findings displayed in the ANALYZE tab.
- `tests/page_model_test.cpp`, `tests/group_diagnostics_test.cpp`, `tests/level_analysis_test.cpp`, `tests/object_inspector_test.cpp`, `tests/object_search_test.cpp`, and `tests/undo_history_test.cpp`: standalone regression tests.
- `.github/workflows/build.yml`: model and diagnostics tests plus Windows Geode build workflow.

The current control center is an early foundation. Counts are a read-only snapshot captured when the popup opens; they do not update while it remains open. The Groups tab lists regular group IDs and the number of objects assigned to each, sorted by group ID, with seven groups per page and previous/next navigation. It also shows up to eight current editor object-slot indices per group (with a remaining-count indicator for larger groups). These are positions in the current `getAllObjects()` snapshot, not stable object IDs; they can change after edits and are diagnostic references only. The underlying group-analysis model supports reverse lookup from an editor object slot to all of its regular group IDs, per-group detail pagination (12 entries per page by default), and safe page/group selection helpers. Clickable group selectors build a fresh selection from the live editor object list when clicked; the existing selection is replaced only after a non-empty live match list has been built.

The Editor tab includes a live read-only Object Inspector: it reads the current selection from the verified `EditorUI::getSelectedObjects()` binding, supplements it with the editor's single-object selection pointer, maps selected objects to current `getAllObjects()` slots, and shows each selected object's type, regular group IDs, and (where exposed) configured trigger target group. The **REFRESH SEL** action re-reads the current selection while the popup is open; previous/next controls page through one selected object at a time. This inspector does not modify objects. The Editor tab also includes a Trigger Inspector overview: it lists sorted, de-duplicated editor object-slot indices for objects classified by Geometry Dash's `isTrigger()` binding, shows the total, and paginates the list in groups of four with previous/next controls. Its **SELECT TRIGGERS** action re-reads the live editor object list at click time and selects all current trigger objects. It leaves the previous selection unchanged if the editor data is unavailable or no triggers are found. The Editor tab also reads `EffectGameObject::m_targetGroupID` (property 51) only after a successful Geode `typeinfo_cast`. Positive configured target-group IDs are resolved against the same snapshot's regular group memberships; missing groups are reported. This is a read-only property/reference report, not a gameplay execution trace. The Level Analyzer is exposed as a read-only report in the ANALYZE tab; its source findings are the snapshot captured when the control center opens, not a live refresh. Trigger editing, spawn-remap graph analysis, and trigger-chain visualization are not yet implemented. The `GroupDiagnostics` model is read-only and its report is displayed in the Groups tab. It counts invalid object-slot references, non-positive group IDs, repeated valid object/group pairs, and groups with exactly one distinct object member. A single-member group is only a review candidate, not automatically classified as corrupt or deleted. Diagnostics do not write to Geometry Dash objects. Actual add/remove/repair operations are deliberately deferred until a native undo-safe editor API is verified. Group statistics cover regular object groups stored in Geometry Dash 2.2091's `m_groups` array; they do not yet include color groups, opacity groups, or advanced parent/child relationship diagnostics. Group slots are read with a maximum of ten entries per object, matching the binding's fixed-size array. See [Build and smoke-test guide](docs/technical/BUILD_AND_TEST.md).

## Documentation

- [Product and technical specification](docs/PROJECT_OASIS_SPEC.md)
- [Roadmap](docs/ROADMAP.md)
- [Phase 0 plan](docs/plans/PHASE_0_FOUNDATION.md)
- [EdiTool 1.5 feature inventory](docs/research/EDITOOL_1_5_FEATURE_INVENTORY.md)
- [Group editing and undo research](docs/research/GROUP_EDITING_RESEARCH.md)
- [Undo/redo lifecycle research](docs/research/UNDO_REDO_RESEARCH.md)
- [Trigger target-group research](docs/research/TRIGGER_TARGET_RESEARCH.md)
- [Reference log](docs/research/REFERENCE_LOG.md)
- [Geode / GD 2.2091 baseline research](docs/technical/GEODE_BASELINE.md)
- [Build and smoke-test guide](docs/technical/BUILD_AND_TEST.md)
- [Architecture](docs/architecture/ARCHITECTURE.md)
- [Compatibility policy](docs/architecture/COMPATIBILITY.md)
- [Quality gates](docs/QUALITY_GATES.md)
- [Contribution guidelines](CONTRIBUTING.md)

## License

MIT for original Project Oasis code. Third-party dependencies and assets retain their own licenses. No proprietary EdiTool source code is included.
