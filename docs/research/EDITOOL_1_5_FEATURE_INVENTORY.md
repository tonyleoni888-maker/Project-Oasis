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
