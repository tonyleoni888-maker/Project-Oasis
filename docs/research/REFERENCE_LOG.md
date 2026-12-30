# Project Oasis Research Reference Log

Use this log to record primary references used to verify EdiTool 1.5 behavior and the Geode/GD technical baseline.

| ID | Topic | Source / URL | Type | Date checked | What it supports | Status |
|---|---|---|---|---|---|---|
| REF-001 | EdiTool 1.5 | To be supplied/verified | Product documentation or demonstration | — | Full feature inventory | Pending |
| REF-002 | Geode releases v6.1.0 and v6.0.0 | https://github.com/geode-sdk/geode/releases | Official release notes | 2026-12-29 | v6.1.0 release baseline and v6.0.0 stable 2.2091 compatibility milestone | Checked |
| REF-003 | Geode SDK getting started | https://github.com/geode-sdk/docs/blob/main/getting-started/create-mod.md | Official documentation | 2026-12-29 | geode new, generated project files and geode build workflow | Checked; local build pending |
| REF-004 | Geode SDK migration v6 | https://docs.geode-sdk.org/tutorials/migrate-v6 | Official developer documentation | 2026-12-29 | v6 migration guidance for mod developers | Checked |
| REF-005 | Geode mod metadata | https://github.com/geode-sdk/docs/blob/main/mods/configuring.md | Official documentation | 2026-12-29 | mod.json metadata and exact target Geode/GD version declarations | Checked |
| REF-006 | Geometry Dash 2.2091 | User's local game environment | Direct test | — | Runtime compatibility | Pending; requires local build and in-game launch |
| REF-007 | Geode Popup API (v6.1.0) | https://github.com/geode-sdk/geode/blob/v6.1.0/loader/include/Geode/ui/Popup.hpp | Official tagged SDK header | 2026-12-29 | geode::Popup, protected size-based initialization and title API used by OasisPopup | Source checked; compile pending |
| REF-008 | Geode popup tutorial | https://github.com/geode-sdk/docs/blob/main/tutorials/popup.md | Official documentation | 2026-12-29 | Recommended Popup subclass pattern for complex popups | Checked |
| REF-009 | Official Geode template | https://github.com/geode-sdk/template-mods/tree/main/default | Official project template | 2026-12-29 | CMake C++23 project setup and Geode build action workflow | Checked |
| REF-010 | Geometry Dash 2.2091 EditorUI bindings | https://github.com/geode-sdk/bindings/tree/main/bindings/2.2091 | Official generated bindings source | 2026-12-29 | EditorUI::create(LevelEditorLayer*) calls init(LevelEditorLayer*); used to target the editor hook | Source checked; compile pending |
| REF-011 | Geometry Dash 2.2091 selection bindings | https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/inline/EditorPauseLayer.cpp | Official generated bindings source | 2026-12-29 | Confirms the editor's single-selection field and multi-selection accessor used for the read-only selection count | Source checked; compile pending |
| REF-012 | Geometry Dash 2.2091 object/trigger bindings | https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/GeometryDash.bro | Official generated bindings source | 2026-12-29 | Confirms LevelEditorLayer::getAllObjects() and GameObject::isTrigger() declarations used for the read-only trigger count | Source checked; compile pending |
| REF-013 | Geometry Dash 2.2091 group bindings | https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/GeometryDash.bro | Official generated bindings source | 2026-12-30 | Confirms GameObject::m_groups is a pointer to a fixed ten-entry short array and m_groupCount stores the active count; used for regular group statistics | Source checked; compile pending |
| REF-014 | Geometry Dash 2.2091 editor selection implementation | https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/inline/EditorUI.cpp | Official generated bindings source | 2026-12-30 | Confirms EditorUI::deselectAll() and EditorUI::selectObjects(CCArray*, bool) are used by the editor selection implementation; Project Oasis calls them after building a non-empty live group-member array | Source checked; compile and in-game behavior pending |
| REF-015 | Geometry Dash 2.2091 group editing and undo research | https://github.com/geode-sdk/bindings/tree/main/bindings/2.2091 | Official generated bindings source | 2026-12-30 | Confirms available group-related methods including GameObject::addToGroup, removeFromGroup, EditorUI::replaceGroupID, EditorUI::onAssignNewGroupID, and LevelEditorLayer::addToUndoList. The inspected inline onAssignNewGroupID and addObjectToGroup bodies do not themselves show an undo-object registration. This is not proof that all underlying paths are non-undoable, so Project Oasis must not directly mutate group arrays or claim undo-safe group editing until the full native path is verified. | Research in progress; write API not approved |\n| REF-016 | Geometry Dash 2.2091 trigger target group property | https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/GeometryDash.bro | Official generated bindings source | 2026-12-30 | Confirms EffectGameObject::m_targetGroupID is property 51, GameObject::isTrigger(), and Geode typeinfo_cast support. Project Oasis uses type-safe casting to read only EffectGameObject instances, then resolves positive configured target-group IDs against the current regular-group membership snapshot. This is a read-only reference analysis, not a claim that every reference activates on every gameplay path. | Source checked; compile and in-game verification pending |

## Reference rules

- Prefer official documentation, release notes, source repositories and direct reproducible tests.
- Record the exact page/video section or commit when possible.
- A marketing description is not proof of detailed behavior.
- Do not infer missing feature details from a feature name.
- Mark stale or conflicting references and explain the conflict.

## REF-017 — Spawn remap data model (Geometry Dash 2.2091)
- Source: `geode-sdk/bindings`, `bindings/2.2091/GeometryDash.bro` (official generated bindings).
- Verified declarations: `SpawnTriggerAction` stores its remap keys and has constructors accepting a `std::vector<int> const& remapKeys`; `GJBaseGameLayer::generateSpawnRemap()`, `applyRemap(EffectGameObject*, std::vector<int> const&, std::unordered_map<int, int>&)`, and `restoreRemap(...)` are declared.
- Important correction: the inspected 2.2091 bindings do not declare a `SpawnTriggerGameObject` class or per-object `m_remapObjects` / `m_remapKeys` fields. The remap-key vector found near the earlier search result belongs to an action structure, not a generic spawn-trigger object.
- Status: research only. Do not infer the meaning/order of remap-key entries or claim a full source-to-destination remap graph from these declarations alone. A safe read-only inspector needs further verified runtime/serialization evidence before implementation.
