# Project Oasis — Build and Smoke-Test Guide

## Supported baseline

- Geometry Dash: Windows 2.2091
- Geode: v6.1.0
- C++ standard: C++23
- Build system: CMake 3.21 or newer
- Geode SDK: must match the installed Geode release

The manifest targets Windows. Other platforms are not claimed as supported yet. In mod.json, the geode field must be "6.1.0" (without a leading v); the Geode build configuration rejects "v6.1.0" even though the release is commonly written as v6.1.0.

## Prerequisites

1. Install the official Geode CLI.
2. Install the Geode SDK matching Geode v6.1.0.
3. Install CMake 3.21+ and a supported Windows C++ toolchain.
4. Ensure the GEODE_SDK environment variable points to the SDK directory.
5. Confirm the installed game is Geometry Dash 2.2091 with Geode v6.1.0.

## Build the mod

Run from the repository root:

```powershell
geode build
```

If using the Ninja workflow configured by your Geode installation:

```powershell
geode build --ninja
```

## Run the standalone C++ regression tests

```powershell
clang++ -std=c++23 -Wall -Wextra -Werror -pedantic tests/page_model_test.cpp -o build/page_model_test.exe
.\build\page_model_test.exe

clang++ -std=c++23 -Wall -Wextra -Werror -pedantic tests/group_diagnostics_test.cpp -o build/group_diagnostics_test.exe
.\build\group_diagnostics_test.exe
```

Expected result: both executables exit with code 0 and no assertion failures.

## Current verification status

**Windows build and standalone tests verified in GitHub Actions.** Workflow run 52748898671 completed successfully on 2026-12-30. Both the "Page model tests" job and the "Build Windows Geode mod" job concluded with success. The run produced the `geode-build-win` artifact containing `elizium.project-oasis.geode`.

The artifact confirms that the CI pipeline produced a Geode package. It does not confirm that the mod loads or behaves correctly in a real Geometry Dash installation. In-game smoke testing remains outstanding.

## In-game smoke-test checklist

- [ ] Install the generated .geode package into the Geode mods folder.
- [ ] Start Geometry Dash 2.2091 with Geode v6.1.0.
- [ ] Confirm Project Oasis appears in the Geode mod list.
- [ ] Confirm the main menu displays the OASIS launch button.
- [ ] Open the Project Oasis control center.
- [ ] Check that Overview, Editor, Art, 3D / AI and Groups tabs switch correctly.
- [ ] Open a level in the editor and test the OASIS editor launch button.
- [ ] Compare object, selection and trigger counts with the test level.
- [ ] Check regular group counts and membership lists against a manually inspected level.
- [ ] Click a group and verify that exactly its current members are selected.
- [ ] Change object order or group membership while the popup is open; verify group selection uses live memberships.
- [ ] Click a group with no current members and verify the existing selection is preserved.
- [ ] Close and reopen the popup and verify the snapshot refreshes.
- [ ] Restart the game and confirm the mod still loads without errors.
- [ ] Record any crash log, UI overlap or unexpected selection behavior before changing code.

## Troubleshooting

- If CMake cannot find Geode, verify GEODE_SDK points to the SDK directory, not the CLI executable.
- If the Geode version differs from v6.1.0, identify the matching SDK and update the documented baseline consistently.
- If the mod builds but does not load, capture the Geode log and the full build output before changing hooks or dependencies.
