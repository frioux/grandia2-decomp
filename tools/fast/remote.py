"""Run one of the fast tools on the build machine from a machine without the compilers.

The sources the tool needs travel on stdin of a single multiplexed ssh command
(no rsync, no container), so a check costs a few network round trips. The
machine and directory are those of tools/remote.sh (REMOTE, REMOTE_DIR). That
directory must have been set up and built: tools/remote.sh make setup check
"""

import json
import os
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

# writes the files it is sent, then becomes the tool
BOOTSTRAP = """
import json, os, sys
job = json.load(sys.stdin)
for path, text in job["files"].items():
    os.makedirs(os.path.dirname(path) or ".", exist_ok=True)
    if not os.path.exists(path) or open(path).read() != text:
        open(path, "w").write(text)
os.environ.update(job["env"], FAST_REMOTE="1")
os.execv(sys.executable, [sys.executable, "-u", *job["argv"]])
"""


def ssh_command():
    control = os.path.expanduser("~/.ssh/g2fast-%C")
    return ["ssh", "-o", "ControlMaster=auto", "-o", f"ControlPath={control}", "-o", "ControlPersist=300"]


def host():
    return os.environ.get("REMOTE", "nobara-pc")


def directory():
    # as tools/remote.sh: one directory per checkout
    name = "repo" if ROOT.name == "grandia2-decomp" else ROOT.name
    return os.environ.get("REMOTE_DIR") or f"grandia2/work/{name}"


def forward(tool, argv, sources=(), fetch=()):
    """Run `tool argv` remotely with `sources` copied over; copy `fetch` paths back."""
    if os.environ.get("FAST_REMOTE"):
        sys.exit("the compilers are missing on the build machine: run tools/remote.sh make setup")
    patterns = ("tools/*.py", "tools/fast/*.py", "tools/fast/*/*.py", "tools/fast/*.[ch]", "include/*.h", "config/symbol_addrs*.txt",
                "parked/*/*.c")
    paths = [p for pattern in patterns for p in ROOT.glob(pattern)]
    for source in sources:
        path = Path(source).resolve()
        if not path.is_relative_to(ROOT):
            sys.exit(f"{source}: must be inside the repository to be sent to {host()}")
        paths.append(path)
    job = {
        # headers that splat writes exist on the build machine only
        "files": {str(p.relative_to(ROOT)): p.read_text() for p in paths if p.is_file()},
        "env": {k: v for k, v in os.environ.items() if k.startswith("FAST_")},
        "argv": [tool, *argv],
    }
    command = f"cd {shlex.quote(directory())} && python3 -c {shlex.quote(BOOTSTRAP)}"
    status = subprocess.run([*ssh_command(), host(), command], input=json.dumps(job), text=True).returncode
    for pattern in fetch:
        source = f"{host()}:{directory()}/./{pattern}"
        # the tool may not have produced it
        subprocess.run(["rsync", "-auR", "-e", shlex.join(ssh_command()), source, f"{ROOT}/"], stderr=subprocess.DEVNULL)
    sys.exit(status)
