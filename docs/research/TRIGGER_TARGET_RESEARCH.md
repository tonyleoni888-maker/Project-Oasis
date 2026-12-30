# Trigger Target Group Research

## Verified 2.2091 bindings

Official source: https://github.com/geode-sdk/bindings/blob/main/bindings/2.2091/GeometryDash.bro

- `GameObject::isTrigger()` identifies trigger objects through the game's binding.
- `EffectGameObject` exposes `m_targetGroupID`, documented in the binding as property 51.
- Geode provides `geode::typeinfo_cast<EffectGameObject*>(...)` for a safe runtime type check before reading subclass fields.

## Project Oasis behavior

The EditorUI snapshot now:
1. Iterates current editor objects.
2. Keeps objects for which `GameObject::isTrigger()` is true.
3. Uses `geode::typeinfo_cast` before reading `EffectGameObject::m_targetGroupID`.
4. Records only positive target group IDs.
5. Resolves each configured ID against the same snapshot's regular group memberships.
6. Reports resolved group membership counts and missing target groups.

The report deliberately says **configured target groups**. It does not claim that every target reference is activated in every gameplay situation. It does not edit triggers, groups, or level data.

## Verification still required

- Compile the Geode-dependent runtime code against the pinned SDK.
- Confirm the editor UI remains readable with many target references.
- Test levels with valid, missing, and empty target groups in Geometry Dash 2.2091.
- Verify that non-`EffectGameObject` trigger subclasses are safely skipped by the type check.
