# Project Oasis Phase 0 Implementation Plan

> Work task-by-task. Keep each task small and independently verifiable.

**Goal:** Establish a clean, reproducible Project Oasis development foundation for Geometry Dash 2.2091 without modifying any existing repository.

**Architecture:** Begin with a minimal Geode mod and a documented feature inventory. Keep future editor systems modular; do not scaffold speculative subsystems before the Geode baseline and feature requirements are verified.

**Tech stack:** C++, Geode SDK, CMake and the supported Geode toolchain; GitHub Actions for CI; Markdown for product and developer documentation. Companion technologies are deferred until their first concrete subsystem is approved.

**Spec:** [docs/PROJECT_OASIS_SPEC.md](../PROJECT_OASIS_SPEC.md)

## Global constraints

- Preserve and extend EdiTool 1.5 functionality; do not substitute a generic editor concept.
- Target Geometry Dash 2.2091 first.
- Windows first; Linux and Android only when their actual runtime/toolchain support is verified.
- `tonyleoni888-maker/geode-mod` must remain untouched.
- MIT applies to original Project Oasis code only.
- No proprietary EdiTool source code may be copied.
- No feature may be labelled complete without real implementation and tests.
- Stability and performance have equal priority.

## Task 1 — Repository foundation

- [x] Create and verify the separate public `Project-Oasis` repository.
- [x] Confirm default branch and write permissions.
- [x] Confirm the repository is independent of `geode-mod`.
- [x] Add initial product documentation and roadmap.
- [x] Add MIT license and contribution guidance.

**Verification:** Repository metadata confirms the correct repository and all changes target only this repository.

## Task 2 — Verify the Geode 2.2091 baseline and create the first source

**Implemented files:** `CMakeLists.txt`, `mod.json`, `src/main.cpp`, `about.md`, `changelog.md`.

- [x] Check the official Geode template conventions.
- [x] Set an explicit Geode v6.1.0 / Windows GD 2.2091 manifest target.
- [x] Create the smallest source-level mod entry point.
- [x] Add a main-menu button and popup as a smoke-test interaction.
- [x] Document the local build and smoke-test procedure in `docs/technical/BUILD_AND_TEST.md`.
- [ ] Verify the user's exact installed Geode version and matching SDK.
- [ ] Build the mod with the target toolchain.
- [ ] Produce and install the `.geode` package.
- [ ] Verify the mod loads and the button works in Geometry Dash 2.2091.

**Verification:** Clean build and successful in-game load are demonstrated; source review or compile-only is insufficient.

## Task 3 — Inventory EdiTool 1.5 features

**Planned files:** `docs/research/EDITOOL_1_5_FEATURE_INVENTORY.md`, `docs/research/REFERENCE_LOG.md`.

- [ ] Collect official documentation, release notes, screenshots/videos supplied by the user, and any source material the user explicitly authorizes for inspection.
- [ ] Record each feature, observed behavior, evidence/reference, status and planned Project Oasis treatment.
- [ ] Separate verified features from assumptions and unknowns.
- [ ] Mark whether each feature is preserved, improved, replaced by a compatible implementation, or deferred.

**Verification:** Every EdiTool 1.5 feature claim has a reference or is explicitly marked unverified.

## Task 4 — Define module boundaries and compatibility policy

- [x] Define initial module boundaries and compatibility constraints in the architecture docs.
- [x] Document platform/version support policy and 3D-to-2D export constraints.

**Verification:** Architecture responsibilities are consistent and do not promise unsupported platforms or native 3D gameplay in Geometry Dash.

## Task 5 — Establish CI and quality gates

- [x] Document unit, integration, in-game, performance and regression test expectations.
- [ ] Add CI for the verified target toolchain.
- [ ] Add formatting/static checks supported by the selected toolchain.
- [ ] Confirm a clean checkout can run the documented build and CI succeeds on the minimal baseline.

**Verification:** CI passes on the minimal baseline, and the documented local build is reproducible.

## Task 6 — Phase 0 review gate

- [ ] Summarize verified environment, feature inventory status, architecture and known risks.
- [ ] List Phase 1 acceptance criteria.
- [ ] Review all changed files and confirm no unrelated repository was touched.

**Verification:** Phase 0 exit criteria in the product spec are either met or explicitly listed as blocked with evidence.
