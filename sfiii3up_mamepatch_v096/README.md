# Street Fighter III 3rd Strike Upper (v0.9.6): MAME patch

This patch adds the `sfiii3up` set to MAME's CPS3 driver, so standalone MAME (or any MAME-based build) can run
3rd Strike Upper from `sfiii3up.zip`.

## What it changes

Four small edits, all in `src/mame/capcom`:

| File | Change |
| --- | --- |
| `cps3.cpp` | A 7th 128 Mbit SIMM slot (`simm7_128mbit`), the `sfiii3up` machine config (3rd Strike's six SIMMs plus the 7th), the set's ROM list and its `GAME` line |
| `cps3.h` | Declarations for the two new functions |
| `sfiii3up_rom.inc` | New file: the set's file list with sizes, CRCs and SHA1s for v0.9.6 |
| `../mame.lst` | The set name, next to `sfiii3na` |

The 7th SIMM holds the classic stages, their music and the new super art plates. Nothing else in MAME changes.

## Apply and build

From the root of a MAME source tree:

```
git apply sfiii3up_mame_v096.patch
```

(or `patch -p1 < sfiii3up_mame_v096.patch`). Then build MAME as usual. For a quick build that only contains the
CPS3 games:

```
make SUBTARGET=cps3 SOURCES=src/mame/capcom/cps3.cpp
```

On Windows, build with MAME's MSYS2 toolchain as described in MAME's own compiling guide.

Checked 2 Dec 2026: the patch applies cleanly to MAME's current source (mamedev/mame master, commit ae344b1,
1 Dec 2026) and the driver compiles there; the same patch is built and running on MAME 0.264.

## Running it

- Put `sfiii3up.zip` (v0.9.6, made with the ROM patch kit in `sfiii3up_rompatch_v096`) in MAME's `roms`
  folder and start `mame sfiii3up`. MAME checks the files inside the zip by CRC and SHA1, not the zip itself,
  so any correctly built copy works. No CHD is needed: it is a NO CD set.
- MAME keeps its own copy of each SIMM in `nvram/sfiii3up`, and that copy is used in place of the zip. When
  updating to a new version of the zip, delete `nvram/sfiii3up` first; otherwise the old version keeps
  running. Deleting it also resets the game's settings.
- The 3RD STRIKE UPPER settings page is in the service menu (F2 in MAME), under 7. CONFIGURATION.

## Future versions

The checksums in `sfiii3up_rom.inc` are for v0.9.6. A new version of the zip needs a new `sfiii3up_rom.inc`
(it is generated with the zip); the rest of the patch stays the same.
