# Version history

3rd Strike Upper grew from a one-character hack into an expanded edition between 30 November and
2 December 2026. In December it was packaged so other people can build and run it.

## How it got here

**A selectable Shin Akuma (v0.1).** It started as 3rd Strike (Asia, 990608) with Shin Akuma, the game's
hidden CPU-only boss, made selectable as GOUKI. It ran in RetroBat as its own system, with its own MAME core.

**The classic stages (v0.2 to v0.7).** This was the biggest job. v0.2 added a seventh SIMM bank to the board.
It holds 23 stages brought over from 2nd Impact and New Generation, in new stage slots, so none of
3rd Strike's own stages had to go. The first pass showed each stage's maps. Much of what the older games draw
with their own code was still missing, though: waterfalls, crowds, props, rain and, on a few stages, whole
background layers. The next five versions closed those gaps stage by stage:

- per-line scrolling for floors and rock faces
- scenery recorded from the original games at the left, middle and right of each stage and replayed in
  3rd Strike
- the extra scroll groups that the older games move without a map layer
- support for 8-bit colour graphics

By v0.7 every stage matched its original game, checked side by side at both ends of the stage.

**Two new fighters (v0.4 to v0.9.2).** v0.4 made Gill playable and gave Gouki his own select icon. v0.5 to
v0.9 rounded Gouki out with:

- colours that follow the button
- the two moves 3rd Strike gave Akuma but not him
- fixes to his throw reactions, a freeze and a palette

v0.9.1 and v0.9.2 fixed the last wrong super art plates for player 2.

**Music (v0.9.3).** The three games share one sound driver, so each classic stage now plays its own game's
music, copied across unchanged.

**Settings (v0.9.4).** A new service-menu page turns each addition on or off. The settings are saved with
the game's own.

**ALL SUPERS (v0.9.5 and v0.9.6).** A switch gives every character all three of his super arts, with
clashing inputs moved to reverse motions. v0.9.6 made the select screen's plates show the new inputs.

**Sharing it (December).** A MAME source patch lets standard MAME run the set, and a ROM patch kit lets
people build `sfiii3up.zip` from their own ROMs. Both are in this repository.

## Versions

Newest first.

### ROM patch kit and repository (16 Dec 2026)

- ROM patch kit (`sfiii3up_rompatch_v096`): builds `sfiii3up.zip` from your own `sfiii3na`, `sfiii2n`
  and `sfiiin` sets. It finds the files by checksum, so split, merged or non-merged sets with any zip names
  work. It lists any missing files by set and checks every file it writes. It comes with a Windows patcher
  and a Python patcher.
- This repository, with the README describing what the game adds.

### MAME source patch (2 Dec 2026)

- `sfiii3up_mamepatch_v096`: adds the `sfiii3up` set to MAME's CPS3 driver (a 7th SIMM slot, the
  machine, the ROM list and the game-list entry). It applies to current MAME and is the same change the
  RetroBat core is built with.

### v0.9.6 (2 Dec 2026)

- With ALL SUPERS on, the super art select plates show the switch's inputs for both players. 19 plates
  show the reverse motion with the same button. 8 supers moved to kick, so their plates were redrawn with
  the kick icon. With the switch off, the game's own plates show.

### v0.9.5 (1 Dec 2026)

- New ALL SUPERS switch (off by default). Every character can use all three of his supers whichever art
  was picked. The picked art still sets the gauge, and each super costs a stock.
- Art I keeps its input. A later art whose input is taken uses quarter-circle back twice with the same
  button, and the third art of a three-way clash uses it with kick. This changes 27 of the 63 supers.
- Air supers work whichever art is picked. Timed supers drain and last as long as on their own art's
  gauge. Gill is unchanged, and the CPU plays as before.

### v0.9.4 (1 Dec 2026)

- New 3RD STRIKE UPPER page in the service menu (7. CONFIGURATION, 3.). Its switches turn Shin Akuma,
  Gill, the New Generation stages, the 2nd Impact stages and the Versus stage select on or off.
- The switches are saved in the cart EEPROM next to the game's own settings, survive a power cycle and
  are reset by DEFAULT.

### v0.9.3 (1 Dec 2026)

- The 23 classic stages play the music they have in their own game: 15 2nd Impact themes and 8 New
  Generation themes. Songs, instruments and samples are copied unchanged, and the samples sit on the 7th
  SIMM.
- Checked against recordings of the original games: same samples, pitch and volume, note for note.
  Round 2 restarts the song, and the time-over jingle still plays.

### v0.9.2 (1 Dec 2026)

- Fixed two player 2 super art plates that showed the wrong super. Gouki's art III read as Yang's
  Tenshin Senkyutai, and Yang's art II was also wrong. Both now match player 1.

### v0.9.1 (1 Dec 2026)

- Rebuilt Gill's player 2 super art plates. They still had the ROM's misspelt MITEOR STRIKE, no numerals
  and a blank art III.

### v0.9 (1 Dec 2026)

- Gouki gets Hyakkishuu with every follow-up: Gou Shou, Gou Jin, the Gou Sai flip throw and the Gou Zan
  slide.
- After Dudley's back throw, Gouki holds his pose until he lands, as Akuma does.

### v0.8 (1 Dec 2026)

- Gouki gets Kongou Kokuretsuzan, frame for frame as Akuma's.
- Gouki fixes: correct animations when thrown by every character, Messatsu Gou Shoryu no longer freezes,
  and the Shun Goku Satsu screen has its proper colours.

### v0.7 (1 Dec 2026)

- Russian lab (red and blue): the hanging chains, the big man in the chair, the glowing tubes, the valve
  wheel and the machine in the foreground are now in.
- Japan cherry blossoms: the man in the purple robe and the girls by the tanuki statue are now in.
- New York graffiti alley: re-recorded across the stage, which adds the purple car at the left end.

### v0.6 (1 Dec 2026)

- Scenery recorded at the left, middle and right of each stage and replayed on Gill temple, Hong Kong
  market, London street, German beer festival, African coast, Brazilian jungle cave, Chinese temple,
  São Paulo street, African savanna and Amber cave.
- Gill temple: its hidden far layer now scrolls at 2nd Impact's speed, which removes a stray pillar in
  the sky.
- African coast and savanna: extra scroll groups for the rocks and the river.
- New York snowy street: 8-bit colour buildings, and two extra scroll groups that bring back the distant
  street.

### v0.5 (1 Dec 2026)

- Gouki's colours follow the button on both sides (punch for the indigo gi, kick for the white one), so a
  mirror match can tell the two apart.
- Volcano: the left end is no longer black. The tower and the dragon statue are recorded across the whole
  stage.

### v0.4 (30 Nov 2026)

- Gill is playable, with his own icon below Alex and his full boss move set: all three supers whichever
  art is picked. His super art plates were rebuilt with the right names and inputs. In Arcade his rival
  is Urien and his final boss is a Gill mirror. In Versus his stage plays the boss intro.
- Gouki has his own select icon, a recoloured Akuma in Ken's old cell. Ken moves to the top right.

### v0.3 (30 Nov 2026)

- Japan waterfall: the rocks and house use 2nd Impact's line scroll, and the waterfall, mist and people
  are replayed.
- Jungle waterfall: the waterfall no longer shows as a black area.
- New York graffiti alley: the far layer's missing corner, crates, barrels and pipe.
- London street, rain: the perspective floor, rain, floor edges, bin, lamps and passing carriage.

### v0.2 (30 Nov 2026)

- 23 classic stages (15 from 2nd Impact, 8 from New Generation) in new stage slots 58 to 80, with their
  graphics on a new 7th SIMM. No 3rd Strike stage is replaced.
- Each fight picks at random between a character's versions of his stage.
- Versus: Start on the VS screen opens a stage list, and a held punch picks the 3rd Strike, 2nd Impact or
  New Generation version.
- Title logo with the ember-red Upper arrow, and a boot screen that reads "3rd STRIKE UPPER" with the
  build date.

### v0.1 (30 Nov 2026)

- Shin Akuma is selectable as GOUKI (Start + Akuma on the select screen), and plain Akuma is named AKUMA.
- Gouki's arcade rival is Ryu, and his win screen shows his own portrait.
- Runs in RetroBat as its own system with its own MAME core.
