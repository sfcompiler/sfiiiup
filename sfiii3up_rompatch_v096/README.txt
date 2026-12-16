STREET FIGHTER III 3RD STRIKE UPPER v0.9.6 - GAME PATCH
=======================================================

This kit builds sfiii3up.zip (the 3rd Strike Upper ROM set) from your own
MAME ROM sets. The patch is not playable on its own.


WHAT YOU NEED
-------------
Three MAME ROM sets (the "no CD" versions):

  sfiii3na   Street Fighter III 3rd Strike (Asia, no CD)
  sfiii2n    Street Fighter III 2nd Impact (Asia, no CD)
  sfiiin     Street Fighter III New Generation (Asia, no CD)

- Split, merged and non-merged sets all work. The patcher finds the files
  by checksum, so the zip names do not matter, and several games can share
  one zip.
- sfiii3n has the same SIMM files as sfiii3na, but the Asia BIOS file
  (sfiii3_asia_nocd.29f400.u2) only comes with sfiii3na.
- No CHD (CD image) is needed.


WINDOWS
-------
1. Put sfiii3up_patcher.exe and sfiii3up_v096.upp in the folder that holds
   the ROM zips, and double-click sfiii3up_patcher.exe.
   Or keep them anywhere and drag the ROM folder onto sfiii3up_patcher.exe.
2. sfiii3up.zip appears in the ROM folder.

The exe is not code-signed, so Windows may show "Windows protected your PC".
Click "More info", then "Run anyway". If you would rather not, use the
Python script below (Python for Windows from python.org).


MAC / LINUX / ANYWHERE WITH PYTHON 3
------------------------------------
  python3 sfiii3up_patcher.py /path/to/roms [output.zip]

Keep sfiii3up_v096.upp next to the script. No extra packages are needed.


CHECKING THE RESULT
-------------------
The patcher checks all 49 files it writes against checksums stored in the
patch (CRC32 and SHA-1), and writes nothing if any of them is wrong. If it
says "Done", the set is correct. If files are missing it lists them by
ROM set.

The zip itself can differ byte for byte from other copies (compression
settings), so compare the files inside it, not the zip's checksum.


PLAYING IT
----------
sfiii3up is not in standard MAME: it uses a seventh SIMM bank. It needs
one of these:

- the custom MAME libretro core (mame_sf3up_libretro.dll) for RetroArch or
  RetroBat, or
- MAME built with the sfiii3up source patch (sfiii3up_mame_v096.patch).

Put sfiii3up.zip in that emulator's ROM folder. The game's new options
(stage select, extra characters, ALL SUPERS and more) are on the
3RD STRIKE UPPER page of the service menu.


FILES IN THIS KIT
-----------------
  sfiii3up_v096.upp        the patch data
  sfiii3up_patcher.exe     Windows patcher
  sfiii3up_patcher.py      Python patcher (same job, any system)
  source/                  source of the Windows patcher, and the licence of
                           miniz, the zip library it uses (MIT)
