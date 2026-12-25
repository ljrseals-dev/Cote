"""Cote acceptance wrapper; gameplay assertions live in the C++ executable."""
import os, subprocess, sys
if len(sys.argv) != 2 or sys.argv[1] != "gameplay":
    raise SystemExit("usage: python3 check.py gameplay")
raise SystemExit(subprocess.run([os.environ.get("COTE_BIN", "build/cote"), "--self-test"], check=False).returncode)
