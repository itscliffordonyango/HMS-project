import subprocess
from pathlib import Path

BACKEND_DIR = Path(__file__).resolve().parent.parent / "backend"
BACKEND_EXECUTABLE = BACKEND_DIR / "main"

def call_backend(command, *args):
    try:
        result = subprocess.run(
            [str(BACKEND_EXECUTABLE), command] + list(args),
            cwd=BACKEND_DIR,
            capture_output=True,
            text=True,
            check=True
        )
        return result.stdout.strip()
    except subprocess.CalledProcessError as e:
        return f"Error: {e.stderr.strip()}"
