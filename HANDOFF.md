# Planetary Conquest 1.11 (DOS) / planetary-conquest-dos: HANDOFF (2026-12-23)

**Status: byte-identical, both editions.** Each `W&WPC.DLL` is TLINK's own output, `cmp -s` exit 0. No post-link step.

| edition | archive (`2 Modules/Games/Planetary Conquest/`) | DLL date | bytes | SHA-256, built and released |
|---|---|---|---|---|
| `mbbs` | `Planetary Conquest 1.11 DOS [5e9bd0].zip` | 1996-04-17 | 216,725 | `56b7c019c7d2d8cf886d3e142ab7d4319334efb66097e59f776d686a39456069` |
| `wg` | `Planetary Conquest 1.11 DOS [e2989d].zip` | 1996-04-09 | 213,653 | `fe67433cc5a583f3813ab89d33be4716c9669a1258bf8831bbecc81577786cb4` |

    python3 build.py [mbbs|wg]      # deletes obj/, ref/ and out/ of the edition, rebuilds, compares; exit 0 = identical
    python3 compare.py [mbbs|wg]    # against a fresh extraction: whole file (cmp -s), then segment by segment

One source makes both. The editions differ in `MAXPLAYERS` (500 or 100), in `free()` (`_FREE` or `_GALFREE`), and in
the SDK they are built with: The Major BBS 6.2 or Worldgroup 1.01.

## Files

- `SRC/`: 37 C files, `PC.H`, `W&WPC.DEF`. No inline assembly, no byte arrays, no `\x` escapes.
- `SRC/LICENSE.C`: the activation check. **Do not publish or commit it.** The same goes for `out/`, `ref/` and `obj/`
  (vendor files). It holds the algorithm only: the code itself is read from the message file at run time.
- `prepare.py` (staging, link order, options), `dos.py` (DOSBox runner), `ne.py` (NE reader), `tools/nedis.py`
  (disassembler: do not run it over the activation check, segment 17, 0000-06AB).
- Written at build time: `W&WPC.H` (message numbers, by `BBSMSX` from the release's `W&WPC.MSG`) and `CRCTABLE.H` (the
  standard CRC-32 table, computed from its polynomial by `prepare.py`).

## Toolchain

All vendor tools, run in DOSBox Staging from the read-only kit `research/point-patches-fromtag/work/td/build/drive`.
`build.py` checks the hashes.

| | |
|---|---|
| Compiler | Borland C++ 3.1 `BCC.EXE` (`87c6dfbad817`), huge model |
| Linker | TLINK 5.1 (`ab8b8b96c1bd`), `/Twd /s /n` |
| Start-up object | Phar Lap 286 `BC3\LIB\C0PHDLL.OBJ` (`6a22aed8ab93`), the vendor's own; no `C0WGDLL.OBJ` |
| Libraries, both | Phar Lap `PHAPI.LIB` (`9a3858381611`) |
| `mbbs` | The Major BBS 6.2 headers, `GALIMP.LIB` (`f2dbdf67b221`), `GSBLIMP.LIB` (`b2d1d7eba42b`) |
| `wg` | headers of `Worldgroup 1.01 DOS Dev Kit.zip`; import libraries made in the build, see below |

Flags: `-2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c [-DWG] -O -Ob -Oe -Os -k- -Ol -Op`, plus warning switches and
`-g255`.

**The import libraries of the `wg` edition.** The original imports from `MAJORBBS` and `GALGSBL`. The libraries in the
Worldgroup 1.01 and 2.00 kits say `MAJORBBS.dll` and `GALGSBL.dll`, which makes the header longer; no kit in the archive
has a Worldgroup library without `.dll`. So the build runs Borland's `IMPLIB.EXE` (`ef489c6a308b`) on the released host
files of `Worldgroup 1.01 DOS [7892b7].zip`, `MAJORBBS.EXE` and `GALGSBL.DLL`. Those are the only inputs; nothing is
taken from the game's DLL. How the author got such a library is not known.

## What is certain and what is not

- The match proves code and data. Names, comments, layout and the file names in `SRC/` are ours. Which functions share
  a file is mostly proven: the order of the relocation records shows where one object file ends.
- `TLINK` does not accept the `&` in a `LIBRARY` line, so the line has no name and TLINK takes the output file's.
- The `ST_` names in `PC.H` are ours, from what each screen does. `ST_GALAXYKEY2` is handled but never set.
- `delaccount()` exists but the module table has NULL for it, in both editions.

## Found in the original, and kept

- `iswinner()` looks at the time of the player's first planet only, again and again, not at each planet.
- `delship()` passes the address of its pointer parameter to `acqbtv()`, not the ship number.
- `editplanet()`, `loadtrades()` and `nothing()` are empty.

Not done: the DLLs were not run on a BBS. Nothing outside this directory was changed, apart from scratch files. Nothing committed.
