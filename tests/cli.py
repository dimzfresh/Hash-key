import base64
import hashlib
from pathlib import Path
import subprocess
import sys
import tempfile


def run(*args, data=b"", code=0):
    result = subprocess.run([sys.argv[1], *args], input=data, capture_output=True)
    if result.returncode != code:
        raise RuntimeError((args, result.returncode, result.stderr))
    return result.stdout.strip()


with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp) / "binary file"
    run(path, code=2)
    for payload in (b"", b"abc", bytes(range(256)) * 256, b"a" * 1000000):
        path.write_bytes(payload)
        digest = hashlib.sha256(payload)
        assert run(path) == digest.hexdigest().encode()
        assert run("--base64", "-", data=payload) == base64.b64encode(digest.digest())
        assert run("--check", digest.hexdigest().upper(), path) == b"OK"
        assert run("--check", "0" * 64, path, code=1) == b"MISMATCH"
    run("--check", "bad", path, code=2)
