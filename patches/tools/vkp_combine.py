#!/usr/bin/env python3
import argparse
from pathlib import Path

APPLY_MARK = "; ---- apply new build"


def flashed_part(text):
	return text[text.rindex(APPLY_MARK):] if APPLY_MARK in text else text


def revert_lines(text):
	lines = []
	for line in text.splitlines():
		line = line.strip()
		if not line or line.startswith((";", "#")):
			continue
		address, data = line.split(":", 1)
		fields = data.split()
		if len(fields) == 1:
			new_bytes, old_bytes = fields[0], "FF" * (len(fields[0]) // 2)
		else:
			old_bytes, new_bytes = fields[0], fields[1]
		lines.append(f"{address}: {new_bytes} {old_bytes}")
	return lines


def main():
	parser = argparse.ArgumentParser(description="Make one VKP that reverts the flashed build and applies a new one.")
	parser.add_argument("flashed", type=Path, help="VKP on the phone (a combined VKP counts by its last part)")
	parser.add_argument("new", type=Path, help="VKP of the new build")
	parser.add_argument("output", type=Path)
	args = parser.parse_args()

	revert = revert_lines(flashed_part(args.flashed.read_text()))
	header = f"; ---- revert {args.flashed.name}: old = flashed bytes, new = original"
	args.output.write_text("\n".join([header, *revert]) + "\n\n" + APPLY_MARK + "\n" + args.new.read_text())
	print(args.output, len(revert), "revert lines")


if __name__ == "__main__":
	main()
