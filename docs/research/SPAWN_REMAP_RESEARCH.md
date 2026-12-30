# Spawn remap research — Geometry Dash 2.2091

## Scope

This note records what the official generated Geode bindings expose for spawn-trigger remapping. It is not a claim that runtime behavior has been fully reverse-engineered.

## Verified declarations

The official `bindings/2.2091/GeometryDash.bro` contains:

- `SpawnTriggerAction`, with constructors accepting a `std::vector<int> const& remapKeys`.
- A `std::vector<int> m_remapKeys` member on an action structure (the nearby declaration is not a generic spawn-trigger GameObject).
- `GJBaseGameLayer::generateSpawnRemap()`.
- `GJBaseGameLayer::applyRemap(EffectGameObject*, std::vector<int> const&, std::unordered_map<int, int>&)`.
- `GJBaseGameLayer::restoreRemap(EffectGameObject*, std::unordered_map<int, int>&)`.
- `GJBaseGameLayer::registerSpawnRemap(std::vector<ChanceObject>&)`.

These declarations establish that remap-key data and runtime remap helpers exist in the 2.2091 binding surface.

## Explicitly not verified

The inspected bindings do **not** declare:

- `SpawnTriggerGameObject`.
- Per-object `m_remapObjects` or `m_remapKeys` fields on a generic spawn-trigger object.
- The exact encoding/order/meaning of each remap-key vector element.
- A complete static mapping from source group IDs to destination group IDs.
- Whether a particular editor object owns or references a runtime `SpawnTriggerAction` in a way that can be inspected safely from the editor.

## Implementation decision

Do not add a guessed spawn-remap graph to Project Oasis. Do not reinterpret unrelated object memory or treat action remap keys as simple group-ID pairs. Further work must first verify the serialization format and the exact object/action relationship using authoritative source or controlled in-game experiments.

Until then, spawn remap analysis remains research-only. Existing configured trigger target-group analysis remains a separate, read-only feature and must not be conflated with spawn remapping.
