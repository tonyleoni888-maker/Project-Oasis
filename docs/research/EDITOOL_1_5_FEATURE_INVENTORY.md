# EdiTool 1.5 Feature Inventory

**Status:** Initial inventory — evidence collection required.

The objective is to preserve and improve the complete EdiTool 1.5 feature set. This document deliberately separates currently reported feature names from verified behavior. Do not treat this initial list as complete or authoritative.

## Evidence status definitions

- **Verified:** Supported by an inspectable primary reference or direct authorized observation.
- **Reported:** Mentioned in project discovery, but detailed behavior/evidence is not yet attached.
- **Unknown:** Needs confirmation.
- **Not applicable:** Confirmed not to exist in the reference product.

## Initial candidate list

| Feature / area | Current status | Evidence needed | Project Oasis treatment |
|---|---|---|---|
| Image Trace | Reported | Official feature page, release notes, screenshots/video | Preserve and improve if verified |
| X-Ray Loupe | Reported | Exact behavior, controls and supported object types | Preserve and improve if verified |
| Trigger Ghost | Reported | Activation/effect visualization behavior | Preserve and improve if verified |
| Group Users / Orphans | Reported | Exact group analysis and cleanup behavior | Preserve and improve if verified |
| Gradient tools | Reported | Gradient types, editing, animation behavior | Preserve and improve if verified |
| Brush Dynamics | Reported | Brush controls, presets and placement behavior | Preserve and improve if verified |
| 3D editor | Reported | Viewport, transforms, scene and export behavior | Preserve and improve if verified |
| Art Agent | Reported | Inputs, generation flow, placement and undo behavior | Preserve and improve if verified |
| Right-click actions (50+ reported) | Reported | Complete action list and context rules | Inventory each action |
| Liquid Glass UI | Reported | Screenshots and interaction details | Recreate independently if desired |
| Drawing tools | Reported | Tool list and behavior | Inventory each tool |
| Text tools | Reported | Tool list and behavior | Inventory each tool |
| Other EdiTool 1.5 features | Unknown | Full release notes, docs, screenshots or demo | Do not omit; add as discovered |

## Per-feature record template

For every verified feature, add:

1. Exact feature name as presented by EdiTool 1.5.
2. Purpose and user workflow.
3. Inputs, controls, outputs and supported object types.
4. Observed behavior and edge cases.
5. Evidence links and capture timestamps/sections where applicable.
6. Status: verified, reported or unknown.
7. Project Oasis decision: preserve, improve, compatible replacement or defer.
8. Acceptance criteria and tests.

## Important

No proprietary EdiTool source code is assumed or copied. Feature continuity is based on observable behavior and documented requirements. Unknown details must remain explicitly unknown until evidence is available.


## Documented EdiTool 1.4 baseline (official public documentation)

The official EdiTool site currently exposes an English 1.4 feature overview and guides. These are valid evidence for the 1.4 baseline only; they do **not** prove that the same behavior is unchanged in 1.5.

| Feature | Evidence-backed behavior in 1.4 | 1.5 status |
|---|---|---|
| Trigger Ghost | Previews Move, Rotate and Scale trigger effects in the editor; multiple preview modes are described. | Continuity in 1.5 still needs confirmation. |
| Group Users | Shows triggers that reference a group and how they use it. | Continuity in 1.5 still needs confirmation. |
| Orphans | Finds triggers with empty targets and groups without references. The 1.4 overview says undo restores deleted triggers, while removing group IDs skips undo history. | Continuity and exact undo behavior in 1.5 need confirmation. |
| Text Tool gradients | Two-color gradients with 2–16 steps; direction is set using two canvas points and previewed before placement. | Continuity in 1.5 still needs confirmation. |
| Brush Dynamics | Brush has a dedicated Dynamics mode. | Continuity in 1.5 still needs confirmation. |
| Image Trace | SVG support is explicitly listed as an improvement in 1.4. | Confirm supported formats and behavior in 1.5. |
| X-Ray Loupe | A one-button switch to Layout mode and individually clearable keybinds are listed as 1.4 improvements. | Confirm continuity in 1.5. |
| Lasso Filter | Reads an object's HSV settings and selects other objects with matching values. | Confirm continuity in 1.5. |
| Polygon tool | Middle mouse rounds the polygon; right mouse moves it; placement can occur without a separate Place click. | Confirm continuity in 1.5. |
| 3D Editor | Dedicated 3D module with build/play workflow, cube/plane/spike primitives, faces, color settings, zones, checkpoints and teleports. | 1.4 guide evidence only; inspect the 1.5 module separately. |
| Art Agent | Prompt-guided art generation from selected block shapes, converted into Geometry Dash objects. The guide says chat is free and drawing generations are metered. | Confirm 1.5 UI, modes, limits and output workflow. |

Primary references:
- EdiTool 1.4 overview / changelog: https://editool.ru/?lang=en
- Installation and menu guide: https://editool.ru/guide?lang=en
- 3D editor guide: https://editool.ru/guide-3d?lang=en
- Art Agent guide: https://editool.ru/art-agent

### EdiTool 1.5 evidence still required

The public `editool.dev` landing page could not be inspected by the current research environment. A third-party indexed repost of an announcement says 1.5 was released and mentions improved right-click actions, one-click gradients, YouTube in Geometry Dash, server migration, fixes and other additions. Treat these as **reported, not verified**, until the original announcement, 1.5 changelog, or a direct product demonstration is available:
- https://telemoon.app/channel/hashinoby (indexed repost of an Axon announcement; secondary source)

Do not implement a guessed version of any reported feature. Capture the exact 1.5 menu, context-menu actions, keybinds, settings and workflows before declaring feature parity.
