# Geode / Geometry Dash 2.2091 Baseline

**Status: Research checked; local toolchain and in-game verification pending.**  
**Target:** Windows + Geometry Dash 2.2091 first.

## Findings from official Geode sources

1. The official Geode getting-started guide instructs developers to create a project with `geode new`. The generated project includes `CMakeLists.txt`, `mod.json`, and a `src` directory. The official guide documents `geode build` and the CMake fallback.
   - https://github.com/geode-sdk/docs/blob/main/getting-started/create-mod.md
2. Geode's official `v6.0.0-alpha.1` release notes explicitly add Geometry Dash 2.209x support and label the release as an alpha intended for developers, with breaking changes expected.
   - https://github.com/geode-sdk/geode/releases/tag/v6.0.0-alpha.1
3. The official mod configuration guide says the manifest must declare the exact Geode target version and Geometry Dash target version.
   - https://github.com/geode-sdk/docs/blob/main/mods/configuring.md

## Consequence for Project Oasis

- GD 2.2091 support requires using a Geode SDK/release line that explicitly supports 2.209x. The cited official release is an alpha, so this is a real stability risk.
- Do not silently build against an older stable SDK and claim 2.2091 support.
- Keep the first mod extremely small until the v6 API migration and SDK compatibility are verified.
- Pin exact SDK/CLI versions once the local environment is available. Do not float against an unpinned `main` branch.
- The 2.2081 compatibility target must be tested separately; do not assume one binary or one SDK build will cover both game versions.

## Pending local verification

| Check | Status | Evidence required |
|---|---|---|
| Windows development environment | Pending | OS, compiler, CMake, Ninja and Geode CLI versions |
| Geometry Dash version | Pending | In-game version screen / installation metadata |
| Geode installation | Pending | Loader version and successful launch |
| Geode SDK for GD 2.2091 | Pending | Exact SDK tag/commit and migration notes |
| Minimal mod compile | Pending | Clean build log and generated `.geode` package |
| In-game load | Pending | Mod visible in Geode and successful editor entry |
| Editor lifecycle | Pending | Open/close editor, load/save level, restart game |

## Important limitation

A repository-only setup cannot prove that a mod works inside the user's installed Geometry Dash. The actual build and in-game load test must run in a configured Windows environment with the target game and Geode installation.
