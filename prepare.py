"""Stage the inputs of the W&WPC.DLL (Planetary Conquest 1.11, DOS) builds in obj/<edition>/ and ref/<edition>/.

One source, SRC/, makes both released DLLs:

    mbbs    The Major BBS 6.2 edition, archive [5e9bd0], Major BBS 6.2 SDK headers and import libraries
    wg      the Worldgroup edition, archive [e2989d], Worldgroup 1.01 SDK headers and import libraries, -DWG

Compiler options are those of the SDK's MAKDLL.CFG, link options those of its link step.  Every other input is a
genuine vendor file that DOS reads from the build kit (K:) or the Worldgroup SDK (H: headers, L: libraries).
"""
import io, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC, OBJ, REF, OUT = (HERE / d for d in ('SRC', 'obj', 'ref', 'out'))
GAMES = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Planetary Conquest')
DLL, MSGFILE = 'W&WPC.DLL', 'W&WPC.MSG'
WG_KIT = GAMES.parents[2] / '4 Source Code & Development/Worldgroup/Worldgroup 1.01 DOS Dev Kit.zip'
WG_HOST = GAMES.parents[2] / '1 Host/Worldgroup DOS/Worldgroup 1.01 DOS [7892b7].zip'
WG_SDK = OBJ / 'wg-sdk'                 # SRC/ of that kit's GALDSRC.ZIP and the two host files below
# The kit's own GALIMP.LIB and GSBLIMP.LIB name the modules MAJORBBS.dll and GALGSBL.dll; the release was linked with
# libraries that say MAJORBBS and GALGSBL.  Borland's IMPLIB makes those from the two host files.
WG_HOST_FILES = {'MAJORBBS.EXE': ('WLRDGRP3.ZIP', 'GALWGS.ZIP'), 'GALGSBL.DLL': ('WLRDGRP2.ZIP', 'GALDLL.ZIP')}
EDITIONS = {
    'mbbs': dict(archive=GAMES / 'Planetary Conquest 1.11 DOS [5e9bd0].zip', mounts=[],
                 sha='56b7c019c7d2d8cf886d3e142ab7d4319334efb66097e59f776d686a39456069',
                 defs='', include=r'K:\BBSV6\SRC', libs=r'K:\BBSV6\DLIB'),
    'wg': dict(archive=GAMES / 'Planetary Conquest 1.11 DOS [e2989d].zip',
               mounts=[('h', WG_SDK / 'SRC'), ('l', WG_SDK / 'HOST')],
               sha='fe67433cc5a583f3813ab89d33be4716c9669a1258bf8831bbecc81577786cb4',
               defs=' -DWG', include='H:\\', libs='C:'),
}
# link order; CRCTABLE is only the CRC-32 table
OBJECTS = ('LOGON START PLAY DELACCT INIT INJECT SHUTDOWN MIDNIGHT HANGUP GLOBAL SCREENS PLANETS FILES RACES TIMERS ODAC SHIPS '
           'TRANSFER ENTER SCORES NAMES INVADE STORE BATTLE SYSOP BAR PORT SLOTS LICENSE COMMAS CRCTABLE LICSHOW CLEARSCR '
           'PAUSESCR LONGSTR CMDLINE DEBUG').split()
CFG = ['-2 -P-c -d -mh! -h -Tt', '-O -DTSC_C -DPHARLAP -K -c{defs}', '-O -Ob -Oe -Os -k- -Ol -Op',
       '-weas -wpin -wamb -wamp -wdef -wnod -w-pro', '-wstv -wuse -wcln -wsig -wucp -g255',
       r'-I.;{include};K:\BC31\INCLUDE;K:\RUN286\INC']
START = r'K:\RUN286\BC3\LIB\C0PHDLL'
LINKFLAGS = '/Twd /s /n'


def member(edition, name):
    """One file of the inner W&WPC.ZIP, straight from the release archive (read only)."""
    return nested(EDITIONS[edition]['archive'], 'W&WPC.ZIP', name)


def nested(archive, *path):
    """A file inside zips inside a zip."""
    data = Path(archive).read_bytes()
    for name in path:
        with zipfile.ZipFile(io.BytesIO(data)) as z: data = z.read(name)
    return data


def worldgroup_sdk():
    """Worldgroup 1.01: the developer kit's headers and the two host files to import from (archives are only read)."""
    for d in ('SRC', 'HOST'): (WG_SDK / d).mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(io.BytesIO(nested(WG_KIT, 'GALDSRC.ZIP'))) as kit:
        for name in kit.namelist():
            if name.startswith('SRC/') and name.endswith('.H'): (WG_SDK / name).write_bytes(kit.read(name))
    for name, zips in WG_HOST_FILES.items(): (WG_SDK / 'HOST' / name).write_bytes(nested(WG_HOST, *zips, name))


def crc32_table():
    """The standard CRC-32 table (polynomial X^32+X^26+...+1, bits reversed), as C initialisers."""
    rows = []
    for value in range(256):
        for _ in range(8): value = value >> 1 ^ (0xedb88320 if value & 1 else 0)
        rows.append(f'     {value}UL,')
    return rows


def main(edition):
    """Fill ref/ and obj/: the original, sources with DOS line ends, the release's message file, batch files."""
    e, obj, ref = EDITIONS[edition], OBJ / edition, REF / edition
    for d in (obj, ref): d.mkdir(parents=True, exist_ok=True)
    if edition == 'wg': worldgroup_sdk()

    def put(name, lines): (obj / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))
    original = member(edition, DLL)
    assert sha256(original).hexdigest() == e['sha'], 'not the expected DLL'
    (ref / DLL).write_bytes(original)
    (obj / MSGFILE).write_bytes(member(edition, MSGFILE))     # BBSMSX makes the message numbers, W&WPC.H, of it
    for f in SRC.iterdir(): (obj / f.name).write_bytes(f.read_bytes().replace(b'\n', b'\r\n'))
    put('CRCTABLE.H', crc32_table())
    put('CC.CFG', [l.format(defs=e['defs'], include=e['include']) for l in CFG])
    libs = [r'K:\RUN286\BC3\LIB\PHAPI', e['libs'] + r'\GALIMP', e['libs'] + r'\GSBLIMP']
    put('BUILD.LNK', [START + ' +'] + [o + ' +' for o in OBJECTS[:-1]] + [
        OBJECTS[-1], DLL, 'W&WPC.MAP', ' '.join(libs) + ' ' + LINKFLAGS, 'W&WPC.DEF'])
    implib = [r'implib GALIMP.LIB L:\MAJORBBS.EXE > IMPLIB.LOG',
              r'implib GSBLIMP.LIB L:\GALGSBL.DLL >> IMPLIB.LOG'] if edition == 'wg' else []
    put('RUN.BAT', ['@echo off', r'path k:\bc31\bin', r'k:\bbsv6\bbsmsx W&WPC > MSX.LOG'] + implib +
        [f'bcc +CC.CFG {o}.C > {o}.LOG' for o in OBJECTS] +
        ['tlink @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto done', 'echo ok > LINK.OK', ':done', 'exit'])
