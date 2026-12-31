# Undo/Redo Lifecycle Research — Geometry Dash 2.2091

## Scope

Before Project Oasis introduces group editing or batch property changes, it must prove that every mutation creates a correct native Geometry Dash undo record, updates editor caches, and can be redone without data loss. This note records the current binding/source evidence. It does **not** approve any write operation.

## Verified native history API

Official 2.2091 declarations:

- [GeometryDash.bro — EditorUI and LevelEditorLayer](https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/GeometryDash.bro)
- [inline/LevelEditorLayer.cpp](https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/inline/LevelEditorLayer.cpp)
- [inline/UndoObject.cpp](https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/inline/UndoObject.cpp)
- [Geode Enums.hpp — UndoCommand](https://github.com/geode-sdk/bindings/blob/main/bindings/include/Geode/Enums.hpp)

The bindings expose:

- `LevelEditorLayer::m_undoObjects` and `m_redoObjects`.
- `LevelEditorLayer::hasAction(bool undo)`, `handleAction(bool undo, CCArray*)`, `undoLastAction()`, and `redoLastAction()`.
- `LevelEditorLayer::addToUndoList(UndoObject*, bool keepRedo)` and `addToRedoList(UndoObject*)`.
- `EditorUI::createUndoObject(UndoCommand, bool addToList)`, `undoLastAction(CCObject*)`, and `redoLastAction(CCObject*)`.

The inspected inline implementation of `LevelEditorLayer::addToUndoList` clears the redo array when `keepRedo` is false, trims the oldest undo entry when the configured capacity is reached, and appends the supplied `UndoObject`. It does not itself capture state or validate that the command matches the mutation. The actual command application is delegated to `handleAction`, whose implementation is not present in the inspected inline source.

## UndoObject and command limits

The official `UndoCommand` enum currently declares:

- `Delete = 1`
- `New = 2`
- `Paste = 3`
- `DeleteMulti = 4`
- `Transform = 5`
- `Select = 6`

There is no named group-membership command in this enum.

The inspected Windows implementation of `UndoObject::init(GameObject*, UndoCommand)` creates and retains a `GameObjectCopy`. The 2.2091 `GameObjectCopy` declaration exposes the object pointer plus position, rotation, flip, and scale fields. It does not expose a regular-group-membership snapshot.

The array-based `UndoObject::init(CCArray*, UndoCommand)` stores a retained array. `initWithTransformObjects` creates `GameObjectCopy` snapshots for the array's objects. These declarations do not establish that arbitrary group membership changes are restored by any of the available command types.

## Group path observations

### Inline group assignment

The inspected `EditorUI::onAssignNewGroupID()` implementation:

1. Builds the selected-object array.
2. Requests a free group ID from the editor layer.
3. Calls `GameObject::addToGroup(groupID)`.
4. Calls `LevelEditorLayer::addToGroup(object, groupID, false)` when the object reports a successful addition.
5. Refreshes the object info label.

That inspected inline body does not visibly create or register an `UndoObject`. This is a narrow source observation, not proof that every native group editing path lacks undo support. Other code paths may use additional mechanisms.

### Group replacement path

The official 2.2091 `GeometryDash.bro` declares:

`EditorUI::replaceGroupID(GameObject* object, int oldID, int newID)`

The declaration maps to a Windows binary address; the inspected `inline/EditorUI.cpp` does **not** contain an implementation body for this method. Therefore, its mutation order, undo registration, group-cache updates, trigger interactions, and failure behavior cannot be established from the available inline source. The method is not safe to call as a presumed undo-aware wrapper merely because it is a native editor method.

The available source also does not provide a complete implementation of the group-edit popup path. This investigation therefore stops at a documented evidence boundary rather than inferring the hidden implementation from the method name or binary address.


### SetGroupIDLayer add/remove operations

The official `bindings/2.2091/inline/SetGroupIDLayer.cpp` provides additional directly inspectable group-edit code. Its Windows implementations of `SetGroupIDLayer::addGroupID(int)` and `removeGroupID(int)`:

- Set `m_addedGroup = true`.
- Operate on either `m_targetObject` or each object in `m_targetObjects`.
- Call `GameObject::addToGroup` / `removeFromGroup` and update the editor layer's group index through `LevelEditorLayer::addToGroup` / `removeFromGroup`.
- Refresh the group-ID buttons.

Neither inspected inline body visibly creates or registers an `UndoObject`, nor do they visibly call an undo helper. This is stronger evidence about these specific popup add/remove paths, but it still does not establish what the non-inline `SetGroupIDLayer::init`, popup close/commit flow, or other callers may do. In particular, `m_addedGroup` could participate in behavior outside the inspected functions; its semantics are not inferred here.

The 2.2091 binding declares `SetGroupIDLayer::create(GameObject*, CCArray*)`, `addGroupID`, `removeGroupID`, `onRemoveFromGroup`, and `callRemoveFromGroup`. The latter two have binary mappings rather than inspected inline bodies. Do not equate the visible add/remove methods with the entire popup transaction.

## Engineering decision

**No Project Oasis group/property mutation is approved yet.**

- Do not write directly to `GameObject::m_groups` or `m_groupCount`.
- Do not assume `UndoCommand::Transform` captures group memberships.
- Do not treat `addToUndoList` as a complete undo implementation.
- Do not call `handleAction` with a guessed command or fabricated `UndoObject`.
- Do not call `replaceGroupID` until its runtime behavior is independently verified.
- Keep group diagnostics, group selection, and Object Inspector read-only.

## Required verification before enabling writes

1. Obtain or inspect a trustworthy implementation trace for `EditorUI::replaceGroupID` and the group-edit popup paths, including every helper they call.
2. Determine how each command's pre-state and post-state are represented and how `handleAction` restores them.
3. Verify whether an existing native command safely covers a group membership operation. If not, design a compatible command only after the actual command dispatcher and object snapshot semantics are understood.
4. Build a minimal isolated test for one selected object and one group change.
5. Verify undo, redo, multi-selection, empty/invalid input, save, reload, and editor cache/label refresh in Geometry Dash 2.2091.
6. Only then implement batch operations, with tests for capacity, duplicate memberships, partial failures, and rollback.

## Current status

The native undo/redo surface is mapped at the declaration and selected inline-implementation level. The inline assignment path and binary-only replacement declaration have been checked, but the complete group-write lifecycle remains unverified. Project Oasis intentionally remains read-only in this area.

The current Windows CI run passed all five standalone test groups and the Windows Geode build. It produced the `geode-build-win` artifact. This confirms compilation and packaging in CI, not an in-game runtime test.
