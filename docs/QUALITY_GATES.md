# Project Oasis Quality Gates

A feature is not complete because its panel renders or its button responds. It is complete only when its behavior, failure handling and supported environments are verified.

## Required gates

### Build
- Reproducible clean build from a fresh checkout.
- Exact toolchain and dependency versions recorded.
- No unresolved compiler warnings treated as harmless without review.

### Functional
- Acceptance criteria written before implementation.
- Tests cover normal use, invalid input, edge cases and cancellation.
- Mutating actions have defined undo/rollback behavior.
- No dead, decorative or fake controls.

### In-game
- Tested in the actual target Geometry Dash version.
- Editor lifecycle and save behavior checked.
- Logs captured for failures and compatibility issues.

### Performance and stability
- No avoidable blocking on the game thread.
- Memory use and large-level behavior measured.
- Stress/regression tests for bulk operations.
- Crash and recovery behavior documented.

### Security
- External assets and plugins treated as untrusted.
- Explicit permissions and trust warnings.
- No claim of native-code sandboxing unless demonstrated.

### Release
- Documentation and changelog updated.
- Known bugs and unsupported targets listed.
- Feature status and test evidence linked.
