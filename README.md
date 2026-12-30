# Project Oasis

**The Ultimate Geometry Dash Editor Extension — Beyond the Editor.**

Project Oasis is a feature-expanded successor to EdiTool 1.5. Its purpose is to preserve and improve the EdiTool 1.5 feature set while adding a broader professional editor toolkit, advanced workflows, 3D/animation pipelines, and optional AI assistance.

> **Current status: early source foundation.** The mod has main-menu and editor launch buttons, an interactive five-tab control center, and an on-open read-only snapshot showing object and selection counts, selection percentage, trigger count, unique regular group IDs, grouped/ungrouped objects, and group memberships. The pure C++ snapshot model and regression tests pass locally with Clang and GCC. The Geode-dependent source still needs a Windows SDK build and in-game verification; advanced editing features are not yet implemented.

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
- `src/editor/EditorUIHook.cpp`: editor launch button, object/selection retrieval, trigger classification, regular group membership scan, and editor context hand-off for live group selection.
- `src/ui/OasisPopup.cpp`: interactive Overview / Editor / Art / 3D & AI / Groups control center.
- `src/ui/OasisPageModel.hpp`: page content, validated level snapshot analysis, and deterministic group aggregation.
- `tests/page_model_test.cpp`: standalone regression tests.
- `.github/workflows/build.yml`: unit-test and Windows Geode build workflow.

The current control center is an early foundation. Counts are a read-only snapshot captured when the popup opens; they do not update while it remains open. The Groups tab lists regular group IDs and the number of objects assigned to each, sorted by group ID, with seven groups per page and previous/next navigation. It also shows up to eight current editor object-slot indices per group (with a remaining-count indicator for larger groups). These are positions in the current `getAllObjects()` snapshot, not stable object IDs; they can change after edits and are diagnostic references only. Duplicate object/group pairs and invalid IDs are excluded from the detailed list. The underlying group-analysis model also supports reverse lookup from an editor object slot to all of its regular group IDs. It now includes a per-group detail model with bounded member pagination (12 entries per page by default), safe missing-group handling and clamped page navigation. The Group Inspector now has clickable group selectors that build a fresh selection from the live editor object list when clicked. It scans each object's current regular group slots instead of trusting the popup's earlier slot indices, so object-slot reordering while the popup is open does not redirect the selection. The existing editor selection is replaced only after a non-empty live match list has been built; missing or empty results leave the current selection unchanged. This source implementation still requires a Geode SDK build and in-game verification. The model now exposes the group IDs on a requested inspector page and validates a requested group selection, resetting its member-page index only after a valid selection. Lookup functions document their sorted-input preconditions; the canonical analysis routine supplies that ordering. Group statistics cover regular object groups stored in Geometry Dash 2.2091's `m_groups` array; they do not yet include color groups, opacity groups, or advanced parent/child relationship diagnostics. Group slots are read with a maximum of ten entries per object, matching the binding's fixed-size array. See [Build and smoke-test guide](docs/technical/BUILD_AND_TEST.md).

## Documentation

- [Product and technical specification](docs/PROJECT_OASIS_SPEC.md)
- [Roadmap](docs/ROADMAP.md)
- [Phase 0 plan](docs/plans/PHASE_0_FOUNDATION.md)
- [EdiTool 1.5 feature inventory](docs/research/EDITOOL_1_5_FEATURE_INVENTORY.md)
- [Reference log](docs/research/REFERENCE_LOG.md)
- [Geode / GD 2.2091 baseline research](docs/technical/GEODE_BASELINE.md)
- [Build and smoke-test guide](docs/technical/BUILD_AND_TEST.md)
- [Architecture](docs/architecture/ARCHITECTURE.md)
- [Compatibility policy](docs/architecture/COMPATIBILITY.md)
- [Quality gates](docs/QUALITY_GATES.md)
- [Contribution guidelines](CONTRIBUTING.md)

## License

MIT for original Project Oasis code. Third-party dependencies and assets retain their own licenses. No proprietary EdiTool source code is included.
