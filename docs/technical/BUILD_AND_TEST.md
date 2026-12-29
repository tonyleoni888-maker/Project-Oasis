# Project Oasis — Build and Smoke-Test Guide

## Supported baseline

- Geometry Dash: Windows 2.2091
- Geode: v6.1.0
- C++ standard: C++23
- Build system: CMake 3.21 or newer
- Geode SDK: must match the installed Geode release

The manifest intentionally targets Windows only. Other platforms are not claimed as supported yet.

## Prerequisites

1. Install the official Geode CLI.
2. Install the Geode SDK matching Geode v6.1.0.
3. Install CMake 3.21+ and a supported Windows C++ toolchain.
4. Ensure the `GEODE_SDK` environment variable points to the SDK directory.
5. Confirm the installed game is Geometry Dash 2.2091 with Geode v6.1.0.

## Build

Run from the repository root:

```powershell
geode build
```

If using the Ninja workflow configured by your Geode installation:

```powershell
geode build --ninja
```

The official Geode CLI is the preferred route because it configures the correct SDK/toolchain integration. The expected output is a `.geode` package in the build output directory, or automatic installation when a Geode CLI profile is configured.

## Smoke-test checklist

- [ ] Build completes without compiler or linker errors.
- [ ] A `.geode` package is produced.
- [ ] Geometry Dash starts without a crash.
- [ ] Project Oasis appears in the Geode mod list.
- [ ] The main menu displays the Project Oasis launch button.
- [ ] Clicking it opens the Project Oasis foundation popup.
- [ ] Closing the popup returns control to the main menu.
- [ ] Restarting the game still loads the mod.
- [ ] No new crash log or repeated error appears.

## Current verification status

**Not yet locally verified.** Repository files are committed, but no build log, generated `.geode` package, or in-game test has been produced in the user's Windows environment. Do not mark Phase 0 complete until the checklist is passed.

## Troubleshooting

- If CMake cannot find Geode, verify `GEODE_SDK` points to the SDK directory, not the CLI executable.
- If the Geode version differs from v6.1.0, do not change the manifest blindly. First install or identify the matching SDK and update the documented baseline consistently.
- If the mod builds but does not load, capture the Geode log and the full build output before changing hooks or dependencies.
