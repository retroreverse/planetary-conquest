# Planetary Conquest 1.11 — Worldgroup 3.x NT Port Release Notes

## Overview

This release provides a drop-in **Worldgroup 3.x NT (Win32 PE32)** port of **Planetary Conquest 1.11** (`W&WPC.DLL`), built directly from the unified, byte-exact DOS source tree using Borland C++ 5.0 (`BCC32` + `TLINK32`) and the Worldgroup 3.x NT SDK.

## Changelog (NT Port)

- **Win32 PE32 Port (`nt/`):**
  - Added Borland C++ 5.0 NT build scripts (`nt/build.py`, `nt/BUILD.BAT`), module definition (`nt/W&WPC.DEF` exporting `_init__planet @1`), generated message header (`nt/W&WPC.H`), ANSI input header (`nt/ain.h`), and Btrieve-to-DFA compatibility layer (`nt/wg3_compat.c`).
  - Wired `--target nt` in top-level `build.py` while keeping both DOS editions (`mbbs` and `wg`) 100% byte-exact (`cmp -s` exit 0).
- **On-Disk Btrieve & `.REF` Binary Compatibility:**
  - Preserved exact packed 16-bit DOS record layouts under `#ifdef GCWINNT` (`#pragma option -a1` + 16-bit `PCINT` fields), verified with compile-time static assertions matching the original `.VIR` templates and `.REF` file records (`struct player` = 122 bytes, `struct ship` = 2005 bytes, `struct news` = 132 bytes, `struct invasion` = 81 bytes, `struct winner` = 22 bytes).
- **Worldgroup 3.x NT API Bridges:**
  - Bridged MajorBBS 6.2 DOS Btrieve (`btvutl`) calls to Worldgroup 3.x NT DFA API (`dfaOpen`, `dfaSetBlk`, `dfaAcqEQ`, etc.) with `NULL`-buffer/key fallback matching DOS `btvutl`.
  - Replaced DOS interrupt-masked `btuhrt` reads in `ticks()` with `hrtval()`.
  - Implemented `gettnd()` via `fstat()` for `W&WPCWIN.REF` auto-reset timestamp checks.
  - Replaced DOS Phar Lap / text-mode `statscns` debug screen (`DEBUG.C`) with no-op stubs on NT.
  - Resolved Win32 SDK / Borland C++ 5.0 identifier collisions (`copyfile`, `gettext`, `color`) under `#ifdef GCWINNT`.
  - Confirmed 256-line safety (`uacoff()` / `vdaoff()` used throughout; no direct `user[]` or `uac[]` array indexing).

## Installation (Worldgroup 3.x NT)

1. Extract all files into your Worldgroup 3.x NT server directory (e.g., `C:\WGSERV`).
2. Copy the template `.VIR` databases to `.DAT` if installing fresh (or run `RESETPC.BAT`):
   - `W&WPC.VIR` -> `W&WPC.DAT`
   - `W&WPCSHP.VIR` -> `W&WPCSHP.DAT`
   - `W&WPCNEW.VIR` -> `W&WPCNEW.DAT`
3. Add `W&WPC` in Worldgroup Setup / Menu Tree and restart the server.

## Asset Manifest (Built vs. Copied)

| File | Origin | Description |
|---|---|---|
| `W&WPC.DLL` | **Built from source** | Worldgroup 3.x NT Win32 PE32 DLL compiled with Borland C++ 5.0 (`BCC32` + `TLINK32`), exporting `_init__planet @1` |
| `W&WPC.MCV` | **Built from source** | Compiled Worldgroup 3.x NT message catalog generated from `W&WPC.MSG` via `WGSMSX.EXE` |
| `W&WPC.MSG` | Copied (original v1.11) | Original message/configuration definition source |
| `W&WPC.MDF` | Copied (original v1.11) | Original module definition file |
| `W&WPC.VIR` | Copied (original v1.11) | Original virgin Btrieve template for `W&WPC.DAT` (122-byte player records) |
| `W&WPCSHP.VIR` | Copied (original v1.11) | Original virgin Btrieve template for `W&WPCSHP.DAT` (2005-byte ship records) |
| `W&WPCNEW.VIR` | Copied (original v1.11) | Original virgin Btrieve template for `W&WPCNEW.DAT` (132-byte news records) |
| `W&WDEBUG.BIN` | Copied (original v1.11) | Original debug screen binary asset |
| `RESETPC.BAT` | Copied (original v1.11) | Original game reset batch script |
| `W&WPC.DOC` | Copied (original v1.11) | Original sysop documentation |
| `W&WPC.RLN` | Copied (original v1.11) | Original v1.11 release notes |
| `RELEASE_NOTES.md` | **Built / authored** | NT port changelog, installation instructions, and asset manifest |
