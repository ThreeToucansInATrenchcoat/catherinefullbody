"""Compatibility entry point for checking setup linked into the real game executable."""
from pathlib import Path
import runpy
runpy.run_path(str(Path(__file__).resolve().parents[1]/"tests/native_setup_process_check.py"),run_name="__main__")
