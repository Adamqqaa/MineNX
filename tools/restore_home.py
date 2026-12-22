"""Disable a MineNX HOME override on a mounted SD card, retaining all files."""
import argparse
from pathlib import Path
import re


def restore(root: Path, apply: bool = False) -> Path:
    root = root.resolve(strict=True)
    override = root / "atmosphere/contents/0100000000001000"
    version = root / "config/MineNX/toggle/version"
    daemon = override / "exefs.nsp"
    for path in (override, version, daemon):
        if path.resolve(strict=True) != path:
            raise ValueError(f"Unexpected link at {path}")
    if not re.fullmatch(rb"[0-9]{1,4}(?:\.[0-9]{1,4}){2}", version.read_bytes().strip()):
        raise ValueError("Missing or invalid MineNX Toggle version")
    with daemon.open("rb") as stream:
        if stream.read(4) != b"PFS0":
            raise ValueError("Unknown HOME override")
    for slot in range(1000):
        dest = root / "atmosphere" / f"MineNX-disabled-{slot:03}"
        if not dest.exists() and not dest.is_symlink():
            break
    else:
        raise ValueError("No unused backup directory")
    if apply:
        override.rename(dest)
        try:
            saved = dest / "MineNX-version.saved"
            if saved.exists() or saved.is_symlink():
                raise FileExistsError(saved)
            version.rename(saved)
        except OSError:
            dest.rename(override)
            raise
    return dest


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sd_card", type=Path)
    parser.add_argument("--apply", action="store_true", help="Move the entire HOME override out of atmosphere/contents")
    args = parser.parse_args()
    try:
        folder = restore(args.sd_card, args.apply)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    print("Moved HOME to" if args.apply else "Dry run. Would move HOME to", folder)
