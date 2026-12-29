# Compatibility Policy

## Support tiers

- **Primary:** Geometry Dash 2.2091 on Windows, after verified build and in-game tests.
- **Later target:** Geometry Dash 2.2081, only after an explicit compatibility pass.
- **Future/conditional:** Linux and Android, subject to Geode availability, game availability, build support and real device testing.

## Rules

1. Never claim support based only on successful compilation.
2. Record exact game, Geode, SDK, compiler and operating-system versions.
3. Use capability detection where API or runtime behavior differs.
4. Isolate version-specific code behind narrow adapters.
5. Test editor open/close, level load/unload, save, undo and mod disable paths.
6. Mark unsupported features clearly instead of silently degrading destructive operations.
7. Re-run regression tests for every supported target after compatibility changes.

## 3D and file formats

3D workflows must export to content that Geometry Dash can actually consume. File extensions such as `.gmd` must only be advertised when the relevant format and import/export path are verified.
