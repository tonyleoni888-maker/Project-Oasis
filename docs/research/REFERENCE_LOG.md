# Project Oasis Research Reference Log

Use this log to record primary references used to verify EdiTool 1.5 behavior and the Geode/GD technical baseline.

| ID | Topic | Source / URL | Type | Date checked | What it supports | Status |
|---|---|---|---|---|---|---|
| REF-001 | EdiTool 1.5 | To be supplied/verified | Product documentation or demonstration | — | Full feature inventory | Pending |
| REF-002 | Geode releases v6.1.0 and v6.0.0 | https://github.com/geode-sdk/geode/releases | Official release notes | 2026-12-29 | v6.1.0 is the latest published release found; v6.0.0 is the first stable release for GD 2.2091 | Checked |
| REF-003 | Geode SDK getting started | https://github.com/geode-sdk/docs/blob/main/getting-started/create-mod.md | Official documentation | 2026-12-29 | `geode new`, generated project files and `geode build` workflow | Checked; exact target SDK still pending |
| REF-004 | Geode SDK migration v6 | https://docs.geode-sdk.org/tutorials/migrate-v6 | Official developer documentation | 2026-12-29 | v6 migration guidance for mod developers | Checked |
| REF-005 | Geode mod metadata | https://github.com/geode-sdk/docs/blob/main/mods/configuring.md | Official documentation | 2026-12-29 | `mod.json` metadata and exact target Geode/GD version declarations | Checked |
| REF-006 | Geometry Dash 2.2091 | User's local game environment | Direct test | — | Runtime compatibility | Pending; requires local build and in-game launch |

## Reference rules

- Prefer official documentation, release notes, source repositories and direct reproducible tests.
- Record the exact page/video section or commit when possible.
- A marketing description is not proof of detailed behavior.
- Do not infer missing feature details from a feature name.
- Mark stale or conflicting references and explain the conflict.
