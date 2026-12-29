# Project Oasis

**The Ultimate Geometry Dash Editor Extension — Beyond the Editor.**

Project Oasis is a feature-expanded successor to EdiTool 1.5. Its purpose is to preserve and improve the EdiTool 1.5 feature set while adding a broader professional editor toolkit, advanced workflows, 3D/animation pipelines, and optional AI assistance.

> **Current status: Phase 0 — source foundation committed; local build and in-game verification pending.** The repository contains an initial Geode mod entry point and main-menu smoke-test button. It is not yet a verified working release, and no full editor feature is claimed complete.

## Project principles

- EdiTool 1.5 continuity is a core requirement, not an optional inspiration.
- Geometry Dash 2.2091 is the first target; older versions are considered after the baseline.
- Windows first. Linux and Android support depend on verified Geode and game support.
- The in-game Geode mod must remain useful without the optional desktop companion or AI.
- Stability and performance have equal priority.
- Every advertised feature must be implemented, tested, and documented. No fake controls.
- Project Oasis is independent. The existing `tonyleoni888-maker/geode-mod` repository is not a base or write target.

## First build

The initial source contains a minimal `MenuLayer` hook and a main-menu button that opens a foundation popup. It exists only to verify that the mod can load and respond to a click.

See [Build and smoke-test guide](docs/technical/BUILD_AND_TEST.md). The mod must be compiled and tested in the user's Geometry Dash installation before Phase 0 can be marked complete.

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
