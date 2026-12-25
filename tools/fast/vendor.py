"""decomp-permuter, fetched once at a pinned commit into build/fast/vendor/
(gitignored with the rest of build/). It carries its own pycparser, which
levers.py uses too; its only other dependency, `toml`, is covered by the
standard library through toml_shim/.
"""

import io
import os
import shutil
import sys
import tarfile
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
COMMIT = "860b6d95b5350c2677c89b0c195c7bf3bb6bad0b"
URL = f"https://github.com/simonlindholm/decomp-permuter/archive/{COMMIT}.tar.gz"
PERMUTER = ROOT / f"build/fast/vendor/decomp-permuter-{COMMIT}"


def use():
    """Fetch if needed and make `src` and `perm_pycparser` importable."""
    if not PERMUTER.exists():
        partial = PERMUTER.parent / f"partial-{os.getpid()}"
        with urllib.request.urlopen(URL, timeout=120) as response:
            data = response.read()
        with tarfile.open(fileobj=io.BytesIO(data)) as archive:
            archive.extractall(partial, filter="data")
        try:
            os.rename(partial / PERMUTER.name, PERMUTER)
        except OSError:
            if not PERMUTER.exists():
                raise
        shutil.rmtree(partial, ignore_errors=True)
    for path in (str(Path(__file__).parent / "toml_shim"), str(PERMUTER)):
        if path not in sys.path:
            sys.path.insert(0, path)
    return PERMUTER
