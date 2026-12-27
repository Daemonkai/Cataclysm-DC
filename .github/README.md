# Cataclysm: Director's Cut

CDC is a fork of Cataclysm: Dark Days Ahead, kept up to date with the latest experimental, minus the changes that made it worse.

Currently based on upstream <!-- base -->[c1878b6](https://github.com/CleverRaven/Cataclysm-DDA/commit/c1878b6cec3bfffc754ca74dc233ce0be771d4d8)<!-- /base -->.

## Download

Windows builds are on the [releases page](https://github.com/Daemonkai/Cataclysm-DC/releases). Unzip into a new folder and run `cataclysm-dc.exe`. Tilesets and sounds are included.

## What we threw out

<!-- log -->
| Date | PR | What's back |
|---|---|---|
| 2026-12-27 | [#85165](https://github.com/CleverRaven/Cataclysm-DDA/pull/85165) [ Xedra Evolved ] Proficiency lucid dreaming (and [#84784](https://github.com/CleverRaven/Cataclysm-DDA/pull/84784)) | Dreams give Eaters and Dreamers mana again, also when they're sick. A dream used to drain a little instead. Eaters still get no mana over time. |
| 2026-12-25 | [#87000](https://github.com/CleverRaven/Cataclysm-DDA/pull/87000) De-charge a bunch of stuff that should never have had charges (and [#87006](https://github.com/CleverRaven/Cataclysm-DDA/pull/87006), [#87008](https://github.com/CleverRaven/Cataclysm-DDA/pull/87008), [#87180](https://github.com/CleverRaven/Cataclysm-DDA/pull/87180), [#87323](https://github.com/CleverRaven/Cataclysm-DDA/pull/87323), [#87332](https://github.com/CleverRaven/Cataclysm-DDA/pull/87332), [#87817](https://github.com/CleverRaven/Cataclysm-DDA/pull/87817)) | Rods, bolts, scrap, metals, chemicals and other small parts count in stacks again, not as thousands of single items that freeze the game and fill up the tile. The new prices and recipes stay. |
| 2026-12-25 | [#80803](https://github.com/CleverRaven/Cataclysm-DDA/pull/80803) Standardize query_int() | Cancelling an amount prompt really cancels. It used to move everything, or take the full amount at an ATM. |
| 2026-12-24 | [#88235](https://github.com/CleverRaven/Cataclysm-DDA/pull/88235) Migrate dialogue window to imgui | No more placeholder drawing when whoever you're talking to has no portrait. The new window stays. |
| 2026-12-23 | [#88949](https://github.com/CleverRaven/Cataclysm-DDA/pull/88949) You kill it; they own it | Loot from things you kill in someone else's territory isn't stolen. |
| 2026-12-23 | [#87329](https://github.com/CleverRaven/Cataclysm-DDA/pull/87329) Blacklist a whole bunch of recipes in Aftershock | Craft bows, crossbows, clubs, anvils and stone tools in Aftershock. |
| 2026-12-23 | [#86580](https://github.com/CleverRaven/Cataclysm-DDA/pull/86580) The golden rule for psychopaths | Psychopaths can carry on as one of their followers after dying. |
| 2026-12-23 | [#85753](https://github.com/CleverRaven/Cataclysm-DDA/pull/85753) Remove reach attacks across z-levels (and [#85880](https://github.com/CleverRaven/Cataclysm-DDA/pull/85880)) | Spears and other reach weapons hit things one floor up or down. |
| 2026-12-23 | [#84775](https://github.com/CleverRaven/Cataclysm-DDA/pull/84775) Implement flat tire fault and means to repair it (and [#84888](https://github.com/CleverRaven/Cataclysm-DDA/pull/84888), [#86498](https://github.com/CleverRaven/Cataclysm-DDA/pull/86498), [#86718](https://github.com/CleverRaven/Cataclysm-DDA/pull/86718), [#87250](https://github.com/CleverRaven/Cataclysm-DDA/pull/87250)) | No flat tires. Sharp junk just damages the wheel, like before. |
| 2026-12-23 | [#84277](https://github.com/CleverRaven/Cataclysm-DDA/pull/84277) Getting hurt is bad for your long-term health (and [#84850](https://github.com/CleverRaven/Cataclysm-DDA/pull/84850)) | Healing doesn't eat your health anymore. |
| 2026-12-23 | [#84242](https://github.com/CleverRaven/Cataclysm-DDA/pull/84242) Murdering humans('monsters') is still murdering humans | Killing civilians is regular guilt again, not the full murder penalty. |
| 2026-12-23 | [#83963](https://github.com/CleverRaven/Cataclysm-DDA/pull/83963) Multiple simultaneous and devastating deep nerfs to fire vs monsters (and [#84040](https://github.com/CleverRaven/Cataclysm-DDA/pull/84040)) | Fire hurts monsters like it used to, and they come to quiet sounds again. Two bug fixes from the PR stay. |
| 2026-12-23 | [#86393](https://github.com/CleverRaven/Cataclysm-DDA/pull/86393) Mirror monster fire nerfs on the player side | Fire burns you and NPCs like it used to. |
| 2026-12-23 | [#80780](https://github.com/CleverRaven/Cataclysm-DDA/pull/80780) Obsolete Stats through Skills (and [#80883](https://github.com/CleverRaven/Cataclysm-DDA/pull/80883)) | The Stats Through Skills mod. |
| 2026-12-23 | [#82843](https://github.com/CleverRaven/Cataclysm-DDA/pull/82843) Remove Stats Through Kills and supporting code | The Stats Through Kills mod. |
| 2026-12-23 | [#82143](https://github.com/CleverRaven/Cataclysm-DDA/pull/82143) Obsolete and remove "speedydex" (and [#82205](https://github.com/CleverRaven/Cataclysm-DDA/pull/82205)) | The SpeedyDex mod. |
| 2026-12-23 | [#82757](https://github.com/CleverRaven/Cataclysm-DDA/pull/82757) Jackhammers cannot tunnel through walls (and [#84215](https://github.com/CleverRaven/Cataclysm-DDA/pull/84215)) | Jackhammers go through walls again, auto-mining included. |
| 2026-12-23 | [#81921](https://github.com/CleverRaven/Cataclysm-DDA/pull/81921) Cannot trap a monster and use it as an infinite training dummy (and [#82141](https://github.com/CleverRaven/Cataclysm-DDA/pull/82141), [#86232](https://github.com/CleverRaven/Cataclysm-DDA/pull/86232)) | No limit on how much one monster can teach you. Zombies that got back up count again too. |
| 2026-12-23 | [#81381](https://github.com/CleverRaven/Cataclysm-DDA/pull/81381) Remove toggling skill training on/off | You can switch off training for a skill. Driving still costs no focus. |
| 2026-12-23 | [#81380](https://github.com/CleverRaven/Cataclysm-DDA/pull/81380) Guilt trip murderers for more than 7 minutes | Guilt for murder fades in 2 days at most, not 14. |
| 2026-12-23 | [#81357](https://github.com/CleverRaven/Cataclysm-DDA/pull/81357) Remove almost all consumption bonuses from cannibals, make human flesh tank morale (and [#81379](https://github.com/CleverRaven/Cataclysm-DDA/pull/81379)) | Cannibals enjoy human flesh again. Everyone else still feels awful for a week. |
| 2026-12-23 | [#81191](https://github.com/CleverRaven/Cataclysm-DDA/pull/81191) Revert vehicle cargo sizes to sane values (and [#89176](https://github.com/CleverRaven/Cataclysm-DDA/pull/89176)) | Bigger storage in seats, beds, hatches and stalls, and aisles hold items again. |
| 2026-12-23 | [#86581](https://github.com/CleverRaven/Cataclysm-DDA/pull/86581) Zombie corpses aren't useful | Zombie sinew, Kevlar, Nomex, fat and bones are worth taking again. |
| 2026-12-23 | [#86578](https://github.com/CleverRaven/Cataclysm-DDA/pull/86578) Nobody wants to cooperate with psychopaths | Uncaring characters can recruit people and ask for gear like everyone else. |
| 2026-12-23 | [#85092](https://github.com/CleverRaven/Cataclysm-DDA/pull/85092) Dermatik birth just plain kills you | Dermatik birth wrecks the body part, but you can live through it. |
| 2026-12-23 | [#83956](https://github.com/CleverRaven/Cataclysm-DDA/pull/83956) Don't save quickloaded/corrupt gamestates (and [#84082](https://github.com/CleverRaven/Cataclysm-DDA/pull/84082)) | You can save again after a quickload. The debug setup that blocks saving stays. |
| 2026-12-23 | [#83001](https://github.com/CleverRaven/Cataclysm-DDA/pull/83001) Add an external option to enforce stat caps and set it for core game | Strength, dexterity, intelligence and perception can go over 20 again. |
| 2026-12-23 | [#80639](https://github.com/CleverRaven/Cataclysm-DDA/pull/80639) Adjust world sliders for actually different gameplay experiences (and [#80747](https://github.com/CleverRaven/Cataclysm-DDA/pull/80747)) | Seven difficulty levels, city levels from remote to megacity, and the choice of how many random NPCs you meet. Plus a new slider for forests. |
| 2026-12-23 | [#79310](https://github.com/CleverRaven/Cataclysm-DDA/pull/79310) Move most world/debug options to externals (and [#80640](https://github.com/CleverRaven/Cataclysm-DDA/pull/80640), [#81245](https://github.com/CleverRaven/Cataclysm-DDA/pull/81245)) | Exact numbers for monster and item spawns, monster speed and toughness, evolution, season length, construction time, and endless seasons, days or nights. |
| 2026-12-23 | [#86053](https://github.com/CleverRaven/Cataclysm-DDA/pull/86053) Move city size and spacing options to `region_settings_city` object (and [#85382](https://github.com/CleverRaven/Cataclysm-DDA/pull/85382)) | City size and distance are world options again, no cities included. In small-town worlds, evac shelters and other big places settle for small towns. Mods with their own cities keep them. |
| 2026-12-23 | [#83237](https://github.com/CleverRaven/Cataclysm-DDA/pull/83237) Move more external options to region settings | Forest size is a world option, from no forests to twice as much as usual. |
| 2026-12-23 | [#88551](https://github.com/CleverRaven/Cataclysm-DDA/pull/88551) Move NPC spawntime to region settings | How often random NPCs show up is a world option again, never included. |
| 2026-12-23 | [#64708](https://github.com/CleverRaven/Cataclysm-DDA/pull/64708) remove skill rust option | Skill rust can be on, capped or off. |
| 2026-12-23 | [#83284](https://github.com/CleverRaven/Cataclysm-DDA/pull/83284) Make mutation by radiation default to off | Radiation mutations are a world option again. Still off by default. |
| 2026-12-23 | [#85528](https://github.com/CleverRaven/Cataclysm-DDA/pull/85528) Completely remove legacy point pools from character creation | Point pools, for people who want limits. Freeform stays the default. |
| 2026-12-23 | [#38423](https://github.com/CleverRaven/Cataclysm-DDA/pull/38423) Lower max stat cap in character creation (and [#86250](https://github.com/CleverRaven/Cataclysm-DDA/pull/86250)) | New characters can start with stats up to 99. |
| 2026-12-23 | [#67472](https://github.com/CleverRaven/Cataclysm-DDA/pull/67472) Cataclysm and game start dates are to be set through scenarios | A button for a random start date. |
| 2026-12-23 | [#81329](https://github.com/CleverRaven/Cataclysm-DDA/pull/81329) Obsolete killer drive | The Killer Drive trait. |
| 2026-12-23 | [#82892](https://github.com/CleverRaven/Cataclysm-DDA/pull/82892) Remove animal discord/empathy from starting traits | Start with Animal Empathy or Animal Discord. |
| 2026-12-23 | [#65611](https://github.com/CleverRaven/Cataclysm-DDA/pull/65611) Post Thresh traits shouldn't be starting traits (and [#54146](https://github.com/CleverRaven/Cataclysm-DDA/pull/54146)) | Start with High Adrenaline, Thick-Skinned or Thin-Skinned. |
| 2026-12-23 | [#58804](https://github.com/CleverRaven/Cataclysm-DDA/pull/58804) Meta Progression (and [#58902](https://github.com/CleverRaven/Cataclysm-DDA/pull/58902)) | Scenarios and professions are open from the start. You can still switch the achievement locks on. |
| 2026-12-23 | [#81464](https://github.com/CleverRaven/Cataclysm-DDA/pull/81464) [XEDRA] Move the Archaeologist to XE, modernize the profession | The archaeologist, without Xedra Evolved. |
| 2026-12-23 | [#33966](https://github.com/CleverRaven/Cataclysm-DDA/pull/33966) Removed money-related perks and millionaire profession | The millionaire, bank account included. |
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

The game is made by the [CDDA contributors](https://github.com/CleverRaven/Cataclysm-DDA), we (and by we I mean my friends S\****b and V\***u who inspired me to do this and helped collect prs) just undo a few things. Their README is [here](../README.md). Same license as the original, [CC BY-SA 3.0](../LICENSE.txt).
