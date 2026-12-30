"""Clean build of both W&WPC.DLL editions (Planetary Conquest 1.11, DOS), then the comparison.

    python3 build.py [mbbs|wg]        # default: both; exit 0 only if every DLL built is byte-identical

Deletes obj/, ref/ and out/ of the edition, stages everything again (prepare.py), then in headless DOSBox Staging:
BBSMSX, BCC, TLINK.  TLINK's output is the DLL; nothing is changed after the link and nothing is taken from the
original DLL.
"""
import shutil, subprocess, sys
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import dos, prepare

TOOLS = {'BC31/BIN/BCC.EXE': '87c6dfbad817', 'BC31/BIN/TLINK.EXE': 'ab8b8b96c1bd',
         'BC31/BIN/IMPLIB.EXE': 'ef489c6a308b', 'BBSV6/BBSMSX.EXE': 'dec916da1c16',
         'RUN286/BC3/LIB/C0PHDLL.OBJ': '6a22aed8ab93', 'RUN286/BC3/LIB/PHAPI.LIB': '9a3858381611',
         'BBSV6/DLIB/GALIMP.LIB': 'f2dbdf67b221', 'BBSV6/DLIB/GSBLIMP.LIB': 'b2d1d7eba42b'}
WG_TOOLS = {'SRC/GCOMM.H': '61f8988b5bf8', 'SRC/MAJORBBS.H': '41949b9b5bee',
            'HOST/MAJORBBS.EXE': '1d57c6767d2a', 'HOST/GALGSBL.DLL': '0ecbbce73a60'}


def check(path, sha):
    assert sha256(path.read_bytes()).hexdigest().startswith(sha), f'{path} is not the expected file'


def build(edition):
    obj, ref, out = (d / edition for d in (prepare.OBJ, prepare.REF, prepare.OUT))
    for d in (obj, ref, out): shutil.rmtree(d, ignore_errors=True)
    if edition == 'wg': shutil.rmtree(prepare.WG_SDK, ignore_errors=True)
    prepare.main(edition)
    if edition == 'wg':
        for f, sha in WG_TOOLS.items(): check(prepare.WG_SDK / f, sha)
    dos.EXTRA[:] = prepare.EDITIONS[edition]['mounts']
    bad = dos.run(obj, 'RUN.BAT', 1800) != 0
    for d in obj.glob('xdg-*'): shutil.rmtree(d)
    warned = 0
    for o in prepare.OBJECTS:
        log = obj / f'{o}.LOG'
        lines = log.read_text('latin1').splitlines() if log.exists() else []
        errors = [l for l in lines if l.startswith(('Error', 'Fatal'))]
        warned += sum(l.startswith('Warning') for l in lines)
        made = (obj / f'{o}.OBJ').exists()
        if errors or not made: bad = True; print(f'{o}: object {"made" if made else "MISSING"}', *errors, sep='\n    ')
    link = (obj / 'LINK.LOG').read_text('latin1') if (obj / 'LINK.LOG').exists() else 'Error: not run'
    for l in link.splitlines():
        if 'rror' in l or 'arning' in l or 'ndefined' in l: print('TLINK:', l)
    print(f'{edition}: {len(prepare.OBJECTS)} C files, {warned} compiler warnings (obj/{edition}/*.LOG)')
    if bad or not (obj / 'LINK.OK').exists(): print(f'{edition}: build failed'); return 1
    out.mkdir(parents=True)
    shutil.copyfile(obj / prepare.DLL, out / prepare.DLL)
    return 0


def main(editions):
    for tool, sha in TOOLS.items(): check(dos.KIT / tool, sha)
    failed = [e for e in editions if build(e)]
    rc = subprocess.run([sys.executable, '-B', str(prepare.HERE / 'compare.py'), *editions]).returncode
    return 1 if failed else rc


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:] or list(prepare.EDITIONS)))
