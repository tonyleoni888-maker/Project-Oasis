# Project Oasis — Build and Smoke-Test Guide

## Supported baseline

- Geometry Dash: Windows 2.2091
- Geode: v6.1.0
- C++ standard: C++23
- Build system: CMake 3.21 or newer
- Geode SDK: must match the installed Geode release

The manifest intentionally targets Windows only. Other platforms are not claimed as supported yet. In mod.json, the geode field must be "6.1.0" (without a leading v); the Geode build configuration rejects "v6.1.0" even though the release is commonly written as v6.1.0.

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

The official Geode CLI is the preferred route because it configures the correct SDK/toolchain integration. The expected output is a .geode package in the build output directory, or automatic installation when a Geode CLI profile is configured.

## Run the standalone C++ regression tests

The page/snapshot model and group diagnostics have no Geometry Dash dependency and can be tested independently:

```powershell
clang++ -std=c++23 -Wall -Wextra -Werror -pedantic tests/page_model_test.cpp -o build/page_model_test.exe
.\\build\\page_model_test.exe

clang++ -std=c++23 -Wall -Wextra -Werror -pedantic tests/group_diagnostics_test.cpp -o build/group_diagnostics_test.exe
.\\build\\group_diagnostics_test.exe
```

Expected result: both executables exit with code 0 and no assertion failures. The tests cover page definitions, honest planned-feature status text, level snapshot and selection-percentage bounds, trigger counts, unique regular groups, grouped/ungrouped objects, group memberships, invalid object slots, invalid group IDs, duplicate assignments, single-member groups, empty inputs and invalid object-count handling.

## In-game smoke-test checklist

- [ ] Build completes without compiler or linker errors.
- [ ] A .geode package is produced.
- [ ] Geometry Dash starts without a crash.
- [ ] Project Oasis appears in the Geode mod list.
- [ ] The main menu displays the OASIS launch button.
- [ ] Clicking it opens the Project Oasis control center and reports that no level is open.
- [ ] Overview, Editor, Art and 3D / AI tabs each change the displayed page.
- [ ] Opening a level in the editor displays the OASIS editor launch button.
- [ ] Clicking the editor button opens the same control center.
- [ ] The popup's on-open snapshot reports the current level's total object count.
- [ ] The popup's on-open snapshot reports the current selection count, including a single selected object.
- [ ] The selected percentage is correct for empty, partially selected and fully selected levels.
- [ ] The trigger count matches the number of trigger objects in the level.
- [ ] Unique regular group count, grouped/ungrouped object counts and membership count match a manually checked test level.
- [ ] Clicking a Group Inspector group selects exactly its current regular-group members in the Geometry Dash editor.
- [ ] Change object order or group membership while the popup is open; clicking a group must use live memberships, not stale snapshot slot indices.
- [ ] Clicking a group with no current members must leave the existing editor selection unchanged.
- [ ] Close and reopen the popup after editing selections/groups; the snapshot should reflect the new state.
- [ ] Closing either popup returns control to the game/editor.
- [ ] Restarting the game still loads the mod.
- [ ] No new crash log or repeated error appears.

## Current verification status

**Partially verified.** Page definitions, snapshot analysis and group diagnostics compile and pass in GitHub Actions with C++23, strict warnings and pedantic mode. The editor hook and Group Inspector read GameObject::m_groups and m_groupCount from the official 2.2091 binding; iteration is limited to the fixed ten-element array and ignores non-positive IDs. The live group-selection action uses EditorUI::deselectAll() and EditorUI::selectObjects(CCArray*, bool) after preparing a non-empty current member array. This source-level API check does not replace a real Geode SDK compile.

The first Windows build attempt failed during CMake configuration because mod.json specified "geode": "v6.1.0" while the SDK version is 6.1.0. The manifest was corrected to "geode": "6.1.0"; the follow-up Windows build is pending. Until that run succeeds, no successful Geode-dependent compile, generated .geode package or in-game verification is claimed.

## Troubleshooting

- If CMake cannot find Geode, verify GEODE_SDK points to the SDK directory, not the CLI executable.
- If the Geode version differs from v6.1.0, do not change the manifest blindly. First identify the matching SDK and update the documented baseline consistently.
- If the popup fails to compile, capture the complete compiler output; do not guess at API replacements.
- If the mod builds but does not load, capture the Geode log and the full build output before changing hooks or dependencies.
