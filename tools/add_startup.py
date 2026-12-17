"""Copy a user-provided Keil startup file to projects that need it."""
import argparse
from pathlib import Path

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("file", type=Path)
parser.add_argument("--apply", action="store_true")
args = parser.parse_args()
if args.file.name.lower() != "startup.a51" or not args.file.is_file():
    parser.error("Select the STARTUP.A51 file supplied with your C51 installation.")
data = args.file.read_bytes()
if not data:
    parser.error("Empty startup file")
count = 0
for project in sorted(root.glob("*/mcu51.uvproj")):
    target = project.with_name("STARTUP.A51")
    if not target.exists() and not target.is_symlink():
        if args.apply:
            with target.open("xb") as out:
                out.write(data)
        count += 1
print("Copied" if args.apply else "Would copy", count, "startup files")
