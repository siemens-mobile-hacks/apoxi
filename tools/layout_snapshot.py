#!/usr/bin/env python3
import argparse
import difflib
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
APOXI_INCLUDE = ROOT / "include"
STUB_INCLUDE = ROOT / "stub"
LIBC_INCLUDE = ROOT / "libc"
BASELINE_DIR = ROOT / "targets" / "baseline"
TOOLCHAIN = ROOT / "cmake" / "toolchain.cmake"
FEATURES = APOXI_INCLUDE / "ApoxiFeatures.hpp"
FEATURE = re.compile(r"\bAPOXI_(?:HAS|NO)_\w+")
FEATURE_DEFINE = re.compile(r"^\s*#\s*define\s+(APOXI_(?:HAS|NO)_\w+)(?:\s+(\S+))?", re.M)
INCLUDE_LINE = re.compile(r'^\s*#\s*include\s*<([^>]+)>', re.M)


def toolchain_flags():
	text = TOOLCHAIN.read_text()
	flags = []
	for block in re.findall(r"set\(_apoxi_common(.*?)\n\)", text, re.S):
		flags += re.sub(r"#[^\n]*", "", block).split()
	cxx = re.search(r"string\(JOIN \" \" CMAKE_CXX_FLAGS_INIT \$\{_apoxi_common\}(.*?)\n\)", text, re.S)
	flags += re.sub(r"#[^\n]*", "", cxx.group(1)).split()
	return [f for f in flags if f not in ("-mlong-calls",)]


def apoxi_header(name):
	return (APOXI_INCLUDE / name).is_file() or (STUB_INCLUDE / name).is_file()


def snapshot_headers():
	headers = set()
	for pattern in ("patches/*/src/*", "patches/*/include/*", "apps/*/src/*", "apps/*/include/*"):
		for src in ROOT.glob(pattern):
			headers.update(h for h in INCLUDE_LINE.findall(src.read_text(errors="replace")) if apoxi_header(h))
	for hdr in APOXI_INCLUDE.rglob("*.h*"):
		if hdr != FEATURES and FEATURE.search(hdr.read_text(errors="replace")):
			headers.add(str(hdr.relative_to(APOXI_INCLUDE)))
	return sorted(headers)


def registered_features():
	return set(re.findall(r"^#if !defined\((APOXI_(?:HAS|NO)_\w+)\)", FEATURES.read_text(), re.M))


def registry_errors(features):
	used = set()
	for hdr in APOXI_INCLUDE.rglob("*.h*"):
		if hdr != FEATURES:
			used.update(FEATURE.findall(hdr.read_text(errors="replace")))
	errors = [f"{FEATURES.name}: {flag} is used in include/ but not registered" for flag in sorted(used - features)]
	errors += [f"{FEATURES.name}: {flag} is registered but not used in include/" for flag in sorted(features - used)]
	return errors


def feature_errors(name, config_dir, features):
	defined = {}
	for flag, value in FEATURE_DEFINE.findall((config_dir / "include" / "apoxi_config.h").read_text()):
		defined[flag] = value
	errors = [f"{name}: {flag} is registered but not defined" for flag in sorted(features - defined.keys())]
	errors += [f"{name}: {flag} is not registered in {FEATURES.name}" for flag in sorted(defined.keys() - features)]
	errors += [f"{name}: {flag} must be 0 or 1, not '{value}'" for flag, value in sorted(defined.items())
		if flag in features and value not in ("0", "1")]
	return errors


def configs():
	result = [("baseline", BASELINE_DIR)]
	for target in sorted((ROOT / "targets").iterdir()):
		if target != BASELINE_DIR and (target / "include" / "apoxi_config.h").is_file():
			result.append((target.name, target))
	return result


def compile_unit(config_dir, headers, work):
	unit = work / "layout.cpp"
	unit.write_text("".join(f"#include <{h}>\n" for h in headers))
	gcc_include = subprocess.run(["arm-none-eabi-gcc", "-print-file-name=include"],
		capture_output=True, text=True, check=True).stdout.strip()
	obj = work / "layout.o"
	cmd = ["arm-none-eabi-g++", *toolchain_flags(),
		"-g", "-gdwarf-5", "-fno-eliminate-unused-debug-types", "-femit-class-debug-always",
		f"-fdump-lang-class={work / 'layout.class'}",
		"-include", str(config_dir / "include" / "apoxi_config.h"),
		"-include", str(FEATURES),
		"-include", str(STUB_INCLUDE / "apoxi_gcc.h"),
		"-I", str(config_dir / "include"), "-I", str(STUB_INCLUDE),
		"-I", str(APOXI_INCLUDE),
		"-isystem", gcc_include, "-isystem", str(LIBC_INCLUDE),
		"-Wno-deprecated-copy", "-c", str(unit), "-o", str(obj)]
	subprocess.run(cmd, check=True)
	return obj, work / "layout.class"


def parse_lang_class(path):
	classes = {}
	vtables = {}
	lines = path.read_text().splitlines()
	i = 0
	while i < len(lines):
		line = lines[i]
		if line.startswith("Class ") and i + 2 < len(lines):
			name = line[6:]
			size = re.search(r"size=(\d+) align=(\d+)", lines[i + 1])
			dsize = re.search(r"base size=(\d+)", lines[i + 2])
			if size and dsize:
				classes[name] = (int(size.group(1)), int(dsize.group(1)), int(size.group(2)))
		elif line.startswith("Vtable for "):
			name = line[11:]
			entries = []
			i += 2
			while i < len(lines) and re.match(r"^\d+\s", lines[i]):
				off, entry = lines[i].split(None, 1)
				entries.append((int(off), entry.replace("(int (*)(...))", "")))
				i += 1
			vtables[name] = entries
			continue
		i += 1
	return classes, vtables


DIE = re.compile(r"^0x([0-9a-f]+):(\s+)(DW_TAG_\w+|NULL)")
ATTR = re.compile(r"^\s+(DW_AT_\w+)\s+\((.*)\)$")


def parse_dwarf(obj):
	out = subprocess.run(["llvm-dwarfdump", "--debug-info", str(obj)],
		capture_output=True, text=True, check=True).stdout
	dies = []
	for line in out.splitlines():
		m = DIE.match(line)
		if m:
			dies.append({"offset": int(m.group(1), 16), "tag": m.group(3), "depth": len(m.group(2)), "attrs": {}})
			continue
		m = ATTR.match(line)
		if m and dies:
			dies[-1]["attrs"][m.group(1)] = m.group(2)
	return dies


def quoted(value):
	m = re.search(r'"(.*)"', value or "")
	return m.group(1) if m else None


def reference(value):
	m = re.match(r"\s*0x([0-9a-f]+)", value or "")
	return int(m.group(1), 16) if m else None


def number(value):
	m = re.match(r"\s*(0x[0-9a-f]+|\d+)", value or "")
	return int(m.group(1), 0) if m else None


def header_name(path):
	if path.startswith(str(STUB_INCLUDE) + "/"):
		return "stub/" + os.path.relpath(path, STUB_INCLUDE)
	return os.path.relpath(path, APOXI_INCLUDE)


def collect_classes(dies):
	roots = (str(APOXI_INCLUDE) + "/", str(STUB_INCLUDE) + "/")
	classes = {}
	anonymous = {}
	scope = []
	for die in dies:
		while scope and scope[-1][0] >= die["depth"]:
			scope.pop()
		tag, attrs = die["tag"], die["attrs"]
		if tag in ("DW_TAG_class_type", "DW_TAG_structure_type", "DW_TAG_union_type", "DW_TAG_namespace"):
			name = quoted(attrs.get("DW_AT_name"))
			qualified = "::".join([s[1] for s in scope if s[1]] + [name]) if name else None
			entry = None
			decl_file = quoted(attrs.get("DW_AT_decl_file")) or ""
			if tag != "DW_TAG_namespace" and not name and decl_file.startswith(roots):
				entry = {"size": number(attrs.get("DW_AT_byte_size")), "members": []}
				anonymous[die["offset"]] = entry
			elif (tag != "DW_TAG_namespace" and qualified and "DW_AT_declaration" not in attrs
					and decl_file.startswith(roots) and qualified not in classes):
				entry = {"size": number(attrs.get("DW_AT_byte_size")), "members": [],
					"file": header_name(decl_file)}
				classes[qualified] = entry
			scope.append((die["depth"], name, entry))
			continue
		owner = scope[-1][2] if scope and scope[-1][0] == die["depth"] - 2 else None
		if owner is None:
			continue
		if tag == "DW_TAG_inheritance":
			owner["members"].append((number(attrs.get("DW_AT_data_member_location")) or 0, None,
				"base", quoted(attrs.get("DW_AT_type")), None))
		elif tag == "DW_TAG_member" and "DW_AT_external" not in attrs and "DW_AT_declaration" not in attrs:
			offset = number(attrs.get("DW_AT_data_member_location"))
			bits = None
			if "DW_AT_bit_size" in attrs:
				bit_offset = number(attrs.get("DW_AT_data_bit_offset"))
				if bit_offset is None:
					bit_offset = offset * 8 if offset is not None else 0
				offset, bits = bit_offset // 8, (bit_offset % 8, number(attrs["DW_AT_bit_size"]))
			owner["members"].append((offset if offset is not None else 0, bits,
				quoted(attrs.get("DW_AT_name")) or "<anonymous>", quoted(attrs.get("DW_AT_type")),
				reference(attrs.get("DW_AT_type"))))
	return classes, anonymous


def render_members(lines, members, anonymous, base, indent):
	for offset, bits, member, typ, ref in members:
		offset += base
		where = f"0x{offset:02x}" + (f":{bits[0]}:{bits[1]}" if bits else "")
		if member == "base":
			lines.append(f"{indent}{where} base {typ}")
		elif ref in anonymous:
			kind = "union" if (typ or "").startswith("union") else "struct"
			lines.append(f"{indent}{where} {member} <anonymous {kind}> size=0x{anonymous[ref]['size'] or 0:x}")
			render_members(lines, anonymous[ref]["members"], anonymous, offset, indent + "  ")
		else:
			lines.append(f"{indent}{where} {member} {typ}")


def render(classes, anonymous, lang_classes, vtables):
	lines = []
	for name in sorted(classes):
		info = classes[name]
		size, dsize, align = lang_classes.get(name, (info["size"], None, None))
		head = f"class {name} size=0x{size:x}" if size is not None else f"class {name}"
		if dsize is not None and dsize != size:
			head += f" dsize=0x{dsize:x}"
		if align is not None:
			head += f" align={align}"
		lines.append(f"{head}  # {info['file']}")
		render_members(lines, info["members"], anonymous, 0, "  ")
		for off, entry in vtables.get(name, []):
			lines.append(f"  vtable {off // 4:3d} {entry}")
		lines.append("")
	return "\n".join(lines)


def generate(config_dir, headers):
	with tempfile.TemporaryDirectory(prefix="layout-", dir=os.environ.get("TMPDIR")) as tmp:
		work = Path(tmp)
		obj, class_dump = compile_unit(config_dir, headers, work)
		lang_classes, vtables = parse_lang_class(class_dump)
		classes, anonymous = collect_classes(parse_dwarf(obj))
		return render(classes, anonymous, lang_classes, vtables)


def main():
	parser = argparse.ArgumentParser(description="APOXI class layout snapshots for every target")
	parser.add_argument("mode", choices=["check", "update"])
	parser.add_argument("--target", action="append", help="only this config (baseline or a target dir name)")
	args = parser.parse_args()

	headers = snapshot_headers()
	features = registered_features()
	errors = registry_errors(features)
	if errors:
		print("\n".join(errors), file=sys.stderr)
		return 1
	failed = False
	for name, config_dir in configs():
		if args.target and name not in args.target:
			continue
		errors = feature_errors(name, config_dir, features)
		if errors:
			print("\n".join(errors), file=sys.stderr)
			failed = True
			continue
		snapshot = config_dir / "layout.snapshot"
		try:
			text = generate(config_dir, headers)
		except subprocess.CalledProcessError as e:
			print(f"{name}: {e.cmd[0]} failed with status {e.returncode}", file=sys.stderr)
			failed = True
			continue
		old = snapshot.read_text() if snapshot.exists() else ""
		if text == old:
			print(f"{name}: ok")
			continue
		if args.mode == "update":
			snapshot.write_text(text)
			print(f"{name}: updated {snapshot}")
			continue
		failed = True
		print(f"{name}: layout differs from {snapshot}")
		sys.stdout.writelines(difflib.unified_diff(old.splitlines(True), text.splitlines(True),
			str(snapshot), "generated", n=2))
	if failed:
		print("review the diff; run 'layout_snapshot.py update' if it is intended", file=sys.stderr)
		return 1
	return 0


if __name__ == "__main__":
	sys.exit(main())
