import subprocess

def call_backend(command, *args):
    try:
        result = subprocess.run(
            ["./main", command] + list(args),
            capture_output=True,
            text=True,
            check=True
        )
        return result.stdout.strip()
    except subprocess.CalledProcessError as e:
        return f"Error: {e.stderr.strip()}"
