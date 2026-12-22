# CDDA Unshitify fork

Cataclysm: Dark Days Ahead, kept up to date with the latest experimental, minus the changes that made it worse.

Currently based on upstream <!-- base -->[303cf02](https://github.com/CleverRaven/Cataclysm-DDA/commit/303cf02157d0b44b6afead7bebd1d463de554f62)<!-- /base -->.

## What we threw out

<!-- log -->
| Date | PR | What's back |
|---|---|---|
| 2026-12-22 | [#88178](https://github.com/CleverRaven/Cataclysm-DDA/pull/88178) You drop it; they own it (and [#88700](https://github.com/CleverRaven/Cataclysm-DDA/pull/88700)) | Stuff you drop in someone else's base stays yours. |
| 2026-12-22 | [#87197](https://github.com/CleverRaven/Cataclysm-DDA/pull/87197) Fungal terrain doesn't spread fire | Fungus burns and the fire spreads again. |
| 2026-12-22 | [#88488](https://github.com/CleverRaven/Cataclysm-DDA/pull/88488) Morale deadening (and [#88950](https://github.com/CleverRaven/Cataclysm-DDA/pull/88950)) | Guilt kills no longer wear down all your morale for good. The old rule is back: you stop caring after 100. |
| 2026-12-22 | [#88823](https://github.com/CleverRaven/Cataclysm-DDA/pull/88823) make it so survivors can only install improvised frames (and [#89150](https://github.com/CleverRaven/Cataclysm-DDA/pull/89150)) | Craft and weld normal steel and extra-light frames. |
| 2026-12-22 | [#88926](https://github.com/CleverRaven/Cataclysm-DDA/pull/88926) remove two nonsensical frame recipes | Craft heavy-duty frames and foldable extra-light frames. |
| 2026-12-22 | [#89201](https://github.com/CleverRaven/Cataclysm-DDA/pull/89201) obsolete earth autodocs/CBM spawns | Labs can have autodocs and bionics again. |
| 2026-12-22 | [#88312](https://github.com/CleverRaven/Cataclysm-DDA/pull/88312) Remove all bandits | Bandits are called bandits. |
| 2026-12-22 | [#90039](https://github.com/CleverRaven/Cataclysm-DDA/pull/90039) add new no cbm installation mutation and add it to the alpha and yuggoth category | Alpha mutants can't lose the ability to install bionics. |
| 2026-12-22 | [#88783](https://github.com/CleverRaven/Cataclysm-DDA/pull/88783) remove bb recipe | You can craft BBs. |
| 2026-12-22 | [#88219](https://github.com/CleverRaven/Cataclysm-DDA/pull/88219) A liberal dose of non purifiable to MEDICAL | Purifier can remove six Medical mutations again, psychosis included. |
| 2026-12-22 | [#88690](https://github.com/CleverRaven/Cataclysm-DDA/pull/88690) [ Magiclysm ] Enchanting adjustments | Enchanted tools and simple weapons, from crowbars to scalpels (Magiclysm only). |
<!-- /log -->

Saves from the official experimental should load fine. Back them up first anyway.

## Building

Same as the original, see [COMPILING.md](../doc/c++/COMPILING.md).

## Credits

The game is made by the [CDDA contributors](https://github.com/CleverRaven/Cataclysm-DDA), we just undo a few things. Their README is [here](../README.md). Same license as the original, [CC BY-SA 3.0](../LICENSE.txt).
