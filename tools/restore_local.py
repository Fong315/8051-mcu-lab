"""Copy matching course dependencies from a local 代码 folder. Never overwrite."""
import argparse
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("--apply", action="store_true", help="copy files after preview")
    args = parser.parse_args()
    source = args.source.resolve(strict=True)
    manifest = json.loads(Path(__file__).with_name("local_files.json").read_text(encoding="utf-8"))
    count = 0
    for name, digest in manifest.items():
        target = (ROOT / name).resolve()
        original = (source / name).resolve()
        target.relative_to(ROOT)
        original.relative_to(source)
        if target.exists() or not original.is_file():
            continue
        data = original.read_bytes()
        if hashlib.sha256(data).hexdigest() != digest:
            print("Skipped different version:", name)
            continue
        count += 1
        if args.apply:
            target.parent.mkdir(parents=True, exist_ok=True)
            with target.open("xb") as out:
                out.write(data)
    print("Copied" if args.apply else "Would copy", count, "files")


if __name__ == "__main__":
    main()
