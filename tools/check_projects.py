"""Check Keil input paths and local includes, without invoking a compiler."""
import json
import re
import argparse
from pathlib import Path
from xml.etree import ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
LOCAL = json.loads((ROOT / "tools/local_files.json").read_text(encoding="utf-8"))


def inspect(project):
    tree = ET.parse(project)
    folder = project.parent
    paths = [folder]
    for node in tree.iter("IncludePath"):
        paths.extend(folder / item.replace("\\", "/") for item in (node.text or "").split(";") if item)
    missing = set()
    for node in tree.iter("FilePath"):
        f = folder / node.text.replace("\\", "/")
        if not f.is_file():
            missing.add(f.relative_to(ROOT).as_posix())
    for f in folder.rglob("*"):
        if f.suffix.lower() not in {".c", ".h"}:
            continue
        for name in re.findall(rb'^\s*#\s*include\s*"([^"]+)"', f.read_bytes(), re.M):
            header = name.decode("ascii")
            if header.lower() in {"reg52.h", "reg51.h"}:
                continue
            choices = [p / header for p in [f.parent] + paths]
            if not any(p.is_file() for p in choices):
                keys = {p.relative_to(ROOT).as_posix() for p in choices}
                missing.update((keys & LOCAL.keys()) or {str(f.relative_to(ROOT)) + " -> " + header})
    return missing


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--strict", action="store_true", help="also fail on missing local dependencies")
    args = parser.parse_args()
    incomplete = 0
    projects = sorted(ROOT.glob("*/*.uvproj"))
    unexpected = set()
    for project in projects:
        missing = inspect(project)
        incomplete += bool(missing)
        print(project.parent.name, ", ".join(sorted(missing)) or "OK")
        unexpected.update(missing - LOCAL.keys())
    print(f"{len(projects)} projects, {len(unexpected)} unexpected missing inputs")
    print(f"{len(projects) - incomplete} resolved, {incomplete} partial")
    if unexpected or not projects or (args.strict and incomplete):
        raise SystemExit(1)
