# Geode / Geometry Dash 2.2091 Baseline

**Status: Official release identified; local toolchain and in-game verification pending.**  
**Target:** Windows + Geometry Dash 2.2091 first.

## Findings from official Geode sources

1. The current latest stable release identified in the official Geode releases is **Geode v6.1.0**. The official v6.0.0 release notes identify v6.0.0 as the first stable release for Geometry Dash 2.2091 and list Geometry Dash 2.209x support. v6.1.0 is the subsequent release and is the baseline selected for Project Oasis.
   - https://github.com/geode-sdk/geode/releases
2. The official Geode getting-started guide instructs developers to create a project with `geode new`. The generated project includes `CMakeLists.txt`, `mod.json`, and a `src` directory. The official guide documents `geode build` and the CMake fallback.
   - https://github.com/geode-sdk/docs/blob/main/getting-started/create-mod.md
3. Geode's official `v6.0.0-alpha.1` release notes explicitly add Geometry Dash 2.209x support and label the release as an alpha intended for developers, with breaking changes expected.
   - https://github.com/geode-sdk/geode/releases/tag/v6.0.0-alpha.1
4. The official mod configuration guide says the manifest must declare the exact Geode target version and Geometry Dash target version.
   - https://github.com/geode-sdk/docs/blob/main/mods/configuring.md

## Consequence for Project Oasis

- Use **Geode v6.1.0 stable** as the initial Project Oasis baseline, subject to confirming the installed loader and matching SDK/toolchain. v6.0.0 is explicitly documented as the first stable release for 2.2091.
- Do not silently build against Geode v5.x or an older SDK and claim 2.2091 support.
- Keep the first mod extremely small until the v6 API migration and SDK compatibility are verified.
- Pin exact SDK/CLI versions once the local environment is available. Do not float against an unpinned `main` branch.
- The 2.2081 compatibility target must be tested separately; do not assume one binary or one SDK build will cover both game versions.

## Pending local verification

| Check | Status | Evidence required |
|---|---|---|
| Windows development environment | Pending | OS, compiler, CMake, Ninja and Geode CLI versions |
| Geometry Dash version | Pending | In-game version screen / installation metadata |
| Geode installation | User reports latest official installer; expected v6.1.0 | Confirm exact version in Geode menu / loader information |
| Geode SDK for GD 2.2091 | Pending | Match SDK/CLI to v6.1.0 and confirm official template |
| Minimal mod compile | Pending | Clean build log and generated `.geode` package |
| In-game load | Pending | Mod visible in Geode and successful editor entry |
| Editor lifecycle | Pending | Open/close editor, load/save level, restart game |

## Important limitation

A repository-only setup cannot prove that a mod works inside the user's installed Geometry Dash. The actual build and in-game load test must run in a configured Windows environment with the target game and Geode installation.
