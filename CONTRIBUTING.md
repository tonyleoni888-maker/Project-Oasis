# Contributing to Project Oasis

Thank you for helping improve Project Oasis.

## Before contributing

- Read [the product specification](docs/PROJECT_OASIS_SPEC.md) and [quality gates](docs/QUALITY_GATES.md).
- Keep changes scoped to this repository. Do not copy proprietary EdiTool source.
- Discuss major architecture or feature changes in an issue before implementing them.
- Use small pull requests with a clear purpose and verification notes.

## Development status

The project is in Phase 0. The exact Geode SDK/toolchain for Geometry Dash 2.2091 is still being verified. Do not invent SDK versions or claim builds pass without logs.

## Pull request checklist

- [ ] The change addresses a documented issue or approved roadmap item.
- [ ] Acceptance criteria are clear.
- [ ] Tests were added or updated where practical.
- [ ] Build/test commands and actual results are recorded.
- [ ] User-facing documentation and changelog are updated where needed.
- [ ] Compatibility limitations and known risks are stated.
- [ ] No unrelated files or repositories were changed.

## Feature completion

A feature is not complete merely because its UI exists. It must work in the supported Geometry Dash environment, handle errors safely, respect undo/rollback requirements, and have relevant tests and documentation.
