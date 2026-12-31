# Changelog

## v0.1.0

- Initial Project Oasis Geode foundation.
- Add main-menu and editor launch buttons.
- Add interactive Overview, Editor, Art, 3D / AI and Groups control-center tabs.
- Add a read-only on-open snapshot of level object and selected-object counts.
- Add validated selected/unselected counts and one-decimal selection percentage formatting.
- Add read-only trigger-object counting to the editor snapshot using the Geometry Dash 2.2091 GameObject binding.
- Add regular group analysis: unique group IDs, grouped/ungrouped objects and group membership totals.
- Show current editor object-slot indices assigned to each regular group (up to eight per group in the report); these indices are diagnostic snapshot positions, not persistent object IDs.
- Add reverse lookup from an editor object slot to all regular group IDs assigned to it.
- Add per-group detail lookup and bounded member pagination (12 entries per page by default), including missing-group, empty-group, zero-page-size fallback and page-boundary handling.
- Document sorted-input preconditions for binary-search group lookups.
- Add group IDs for each inspector page and validated group selection that resets the member page only after a valid selection.
- Wire clickable group selectors, selected-group member detail and member-page navigation into the popup UI.
- Add regression checks for sorted, de-duplicated member slots, reverse lookup, exact member-slot report output and overflow formatting.
- Add standalone regression tests for page content and snapshot analysis.
- Harden group-selector construction so failed UI element creation cannot shift button-to-group index mapping; null slots are safely skipped during refresh.
- Add live Group Inspector selection: clicking a group scans the current editor objects for that regular group and replaces the selection only when at least one current member is found; empty/unavailable results preserve the existing selection.
- Re-read current object/group membership at click time rather than relying on potentially stale snapshot slot indices.
- Add a read-only group diagnostics model for invalid object slots, invalid group IDs, duplicate valid assignments, and single-member groups.
- Add a read-only Trigger Inspector overview in the Editor tab, listing sorted unique editor object slots classified by `GameObject::isTrigger()`, with total count and overflow handling.
- Add live **SELECT TRIGGERS** action: re-read current editor objects on click and select all objects for which `isTrigger()` returns true; preserve the prior selection if no live matches are found or the object list is unavailable.
- Disable the trigger selection action when the popup snapshot contains no triggers.
- Add bounded trigger-list pagination with previous/next controls, page-boundary clamping and page counts.
- Read `EffectGameObject::m_targetGroupID` only after a safe Geode type check and resolve configured positive target-group references against the regular group snapshot.
- Report missing configured target groups without changing trigger or group data.
- Add regression tests for empty, duplicate, invalid, single and paginated trigger-slot inputs.
- Display the read-only diagnostics report directly in the Groups tab alongside selected-group member details.
- Treat single-member groups as review candidates only; no automatic cleanup or mutation is performed.
- Add standalone regression tests for diagnostics and include them in GitHub Actions.
- Correct the Geode metadata version format to geode: 6.1.0 after the first Windows CI configure step rejected the prefixed value v6.1.0.
- Research the official 2.2091 group-editing bindings and document why a native undo-safe write path is not yet approved.
- Verify both standalone test suites and the Windows Geode build successfully in GitHub Actions on 2026-12-30.
- Produce the CI artifact `geode-build-win`, containing `elizium.project-oasis.geode`.
- In-game load, interaction, layout and undo/redo behavior remain unverified; group mutation remains deferred pending undo-safe API verification.
- Fix escaped newline sequences in the configured trigger target report so entries render on separate lines.
- Add a pure read-only Level Analyzer model that aggregates invalid object slots, invalid group IDs, duplicate assignments, unresolved configured trigger targets, and single-member review candidates with error/warning/info severity.
- Add standalone Level Analyzer regression tests for clean reports, severity totals, missing target references, and the non-error classification of single-member groups.
- Correct the Editor tab separator so the trigger target report starts on a new line.
- Add a dedicated ANALYZE tab to the control center, displaying the aggregated read-only level findings with error, warning, and info totals.

- Add a REFRESH action to the ANALYZE tab that re-reads current editor objects and rebuilds group and configured trigger-target diagnostics without modifying the level.

- Add a pure C++ Object Inspector model with deterministic selection ordering, group and trigger-target details, invalid-ID visibility, and paginated reports.

- Integrate the live read-only Object Inspector into the Editor tab using the verified `EditorUI::getSelectedObjects()` binding and the editor's single-selection pointer.
- Add manual selection refresh and previous/next pagination, displaying selected object slots, types, regular group memberships and configured effect-trigger target groups.
- Treat a zero target-group ID as unconfigured rather than a malformed negative ID.
- Add regression coverage for the unconfigured target-group display.
- Correct the Windows build failure caused by a literal escaped newline in the popup page refresh code.

- Map the Geometry Dash 2.2091 undo/redo arrays, history helpers, UndoObject snapshots and declared UndoCommand values in a dedicated research note.
- Document why a generic transform snapshot is not yet approved for group-membership edits.
- Add a tested read-only undo/redo history status model and show native stack entry counts in the Editor tab without invoking history actions.
- Add the undo history model regression test to GitHub Actions.

- Verify the latest Windows CI run: all five standalone C++ test groups passed and the Windows Geode mod build completed successfully; artifact `geode-build-win` was produced.
- Add read-only native undo/redo history counts to the Editor tab; no undo or redo actions are invoked by Project Oasis.
- Inspect the inline Geometry Dash 2.2091 `SetGroupIDLayer::addGroupID` and `removeGroupID` implementations. Both update object and editor group state and refresh group buttons, but neither visible body registers an `UndoObject`; popup transaction behavior remains unverified.
- Document the binary-only `EditorUI::replaceGroupID` declaration and keep all Project Oasis group/property mutation disabled until native undo/redo restoration is proven.
- Repair the REF-015/REF-016 reference-log row boundary and add dedicated references for undo/redo and SetGroupIDLayer research.

- Add a pure C++ read-only object search/filter model for object slot, object/trigger type, regular group membership and configured trigger target text; support combined filters and bounded result pagination.
- Add standalone regression tests for case-insensitive query matching, object-type filters, group filters, combined constraints, empty results, pagination boundaries and source-snapshot immutability.
- Register the object search test executable in GitHub Actions. The new sixth test group and Windows build are awaiting CI verification.
- Object search is currently a tested model only; no in-game search controls or live editor integration are claimed yet.
