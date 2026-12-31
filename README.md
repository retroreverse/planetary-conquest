# Planetary Conquest (`W&WPC.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Planetary Conquest |
| **DLL / Binary ID(s)** | `W&WPC.DLL` |
| **Version(s)** | 1.11 (2 DOS editions) |
| **DOS Platform** | Yes (BC++ 3.1 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32 port) |
| **DOS Byte-Exact** | Tier 1 — Whole-DLL Exact (both editions) |
| **NT Byte-Exact** | N/A (new Worldgroup 3.x NT port) |
| **Humanization** | Full (terse comments) |
| **Source Unification** | Unified DOS + NT single-source tree (`#ifdef GCWINNT`) |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

For the NT target (`nt/build.py`), configure toolchain paths via `RETRO_WORKSPACE` (or `BC5`, `WG3_INC`, `WG3_LIB` environment variables). Native Windows builds can use `nt\BUILD.BAT` with Borland C++ 5.0 (`BC5` and `WGDEV`).

See [RELEASE_NOTES.md](RELEASE_NOTES.md) for the Worldgroup 3.x NT port changelog and drop-in release asset manifest. Original per-target handoff and recovery notes are preserved in `HANDOFF.md`.

## Known Original Bugs & DOS/NT Notes

> Preserved verbatim to maintain byte-exactness (`cmp -s` exit 0) against the original binary.

- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Files:*
    - `TLINK` does not accept the `&` in a `LIBRARY` line, so the line has no name and TLINK takes the output file's.
    - The `ST_` names in `PC.H` are ours, from what each screen does. `ST_GALAXYKEY2` is handled but never set.
    - `delaccount()` exists but the module table has NULL for it, in both editions.

## Preservation & Rights Disclaimer

I claim **no ownership, copyright, or rights of any kind** over this software or this reconstructed source code. All rights remain with the original author(s) and rights holder(s).

This full decompilation is shared solely for historical preservation, education, bug fixing, and keeping decades-old software running on modern systems where the original source code is no longer publicly available. With modern LLMs, anyone can already decompile legacy binaries like this on their own—by sharing the finished reconstruction, I hope to save others from repeating the exact same compute-heavy experiments, wasting time, money, and electricity, and driving up power and GPU prices for everyone else.

- **If you are the original rights holder and lost your source code:** You are completely free to take this reconstruction and make it your own.
- **If you are the original rights holder and do not want this code hosted here:** Please contact me and I will gladly remove the reconstructed source code right away. If removed, I will replace it with a deterministic decompiler and script pipeline so that anyone who already owns an original binary can regenerate the code locally without needing an LLM—avoiding the wasted power, money, time, and hardware/energy cost of repeating the work.
