# Changelog

Version format `YYMM.DDRR` (year, month, day, revision of that day). Newest first. Keep entries to one line where possible.

## 2612.2302

- Source headers name the MIT License; removed a README link to a private repository (T-1387).

## 2612.2301

- Imported into the game project from this GitHub repository, `main` at `2342764` (version 1.4, written for UE 5.5) (T-1375).
- UE 5.8: removed `EngineVersion` from the `.uplugin` and added a missing `#undef LOCTEXT_NAMESPACE`; the rest compiles unchanged.
- Fixed: the eight `ARockGameplayNode_*` subclasses wrote to the editor sprite without a null check, which would crash any commandlet (every cook) and the editor running as a dedicated server.
- New `RockGameplayEventsTests` module: connector binding for all three delegate kinds, logic gate, spawn node, commandlet construction, dropdown filters.
