# Group Editing and Undo Research

## Scope

Project Oasis needs a real Group Manager that can add and remove selected objects from regular groups, replace group IDs, find group users/orphans and support reliable undo/redo. This document records what is verified in the official Geometry Dash 2.2091 generated bindings and what remains unknown.

## Verified declarations and source observations

Official binding sources:

- https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/GeometryDash.bro
- https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/inline/EditorUI.cpp
- https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/inline/LevelEditorLayer.cpp

The bindings expose:

- GameObject::addToGroup(int)
- GameObject::removeFromGroup(int)
- GameObject::belongsToGroup(int)
- EditorUI::replaceGroupID(GameObject*, int, int)
- EditorUI::onAssignNewGroupID()
- LevelEditorLayer::addObjectToGroup(GameObject*, int)
- LevelEditorLayer::addToUndoList(UndoObject*, bool)

The inspected inline implementation of EditorUI::onAssignNewGroupID() gets a free group ID, calls GameObject::addToGroup and LevelEditorLayer::addToGroup for selected objects, then refreshes the object info label. The inspected LevelEditorLayer::addObjectToGroup implementation calls GameObject::addToGroup and LevelEditorLayer::addToGroup. Neither short inline body visibly constructs or registers an UndoObject.

## Undo/redo lifecycle follow-up

The broader undo/redo surface is documented in [UNDO_REDO_RESEARCH.md](UNDO_REDO_RESEARCH.md). The 2.2091 bindings declare the undo and redo arrays, `handleAction`, `addToUndoList`, and the six `UndoCommand` values (Delete, New, Paste, DeleteMulti, Transform, Select). No group-specific command is declared. The inspected `GameObjectCopy` state contains transform fields but does not list regular group memberships. These findings do not prove group editing can never be made undo-safe, but they make it unsafe to assume the generic transform snapshot is sufficient.

## Engineering conclusion

These observations are not enough to conclude that every native group-edit path is non-undoable: other methods or indirect calls may create history entries. They are, however, insufficient evidence to safely invoke these methods from Project Oasis as an undoable batch operation.

Therefore:

1. Do not write directly to GameObject::m_groups or m_groupCount.
2. Do not advertise group add/remove/replace as undo-safe yet.
3. Keep the current diagnostics and group-member selection read-only.
4. Inspect the complete Windows 2.2091 implementation of EditorUI::replaceGroupID, assignNewGroups, relevant UndoCommand values and UndoObject creation/restore paths.
5. Build a minimal isolated experiment only after the native command lifecycle is understood.
6. Add write operations only when an operation can be undone and redone through Geometry Dash's own history and is covered by regression and in-game tests.

## Acceptance criteria for future group writes

- Selected objects are validated before any mutation.
- Group IDs are valid and capacity limits are respected.
- Multi-object changes are atomic or safely rolled back on partial failure.
- Native undo restores every changed object's prior group memberships.
- Native redo reapplies the exact intended memberships.
- Editor group caches and object labels refresh correctly.
- Tests cover full group slots, duplicate IDs, invalid IDs, empty selections and mixed selections.
- A manual 2.2091 in-game test verifies undo, redo, save, reload and no corruption.
