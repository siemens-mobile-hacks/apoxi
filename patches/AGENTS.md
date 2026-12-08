# Patches

How to write in-place firmware patches. This adds to the repository's `AGENTS.md`, whose purpose, code style, and header rules apply here too.

## Reuse the firmware

The firmware already contains most of what a patch needs, tested on the device. Calling it keeps the patch small and its behavior consistent with the rest of the phone.

- Before writing code, look for it in the firmware. If the firmware has it, call it.
- If a function has no address yet, find it and add it to the symbol file: `targets/<fw>/apoxi.ld` for the APOXI API, `<patch>/firmware.ld` for everything else.
- If a class does not match its header, fix the header (see `AGENTS.md`) or find the compile flags that reproduce the firmware. A cast, raw offset, or private copy of the class would hide the mismatch and break silently elsewhere.
- Write an own implementation only when the firmware lacks the code or its code is wrong for the patch.

## Call the firmware through declarations

A declaration lets the compiler check every call and access; a raw address or offset is checked by nothing.

- Firmware code is called only through declared functions and classes: no raw addresses, `void *` wrappers, or vtable offsets.
- Firmware classes outside APOXI are declared in `<patch>/include/`, one header per class, verified like APOXI classes, and their layout is checked with `static_assert`. A region the patch never touches is one padding array named after its offset (`m_pad_1d0c`), or after the member before it when the offset differs between firmwares (`m_pad_after_state`); every member the patch uses has its real name.
- Code never tests the firmware name; the build defines none. What a patch changes is chosen per firmware: its `hooks.S`, and in `CMakeLists.txt` the sources that only serve those hooks.
- A difference between firmwares outside APOXI is set in `targets/<fw>/include/firmware_config.h` and registered in `patches/include/firmware_features.h`, which every patch source includes implicitly:
  - a flag `<SUBSYSTEM>_HAS_<FEATURE>` or `<SUBSYSTEM>_NO_<FEATURE>`, 0 or 1, for a function, member, or feature the firmware has or lacks, with an entry in the APOXI registry format, with firmware names instead of APOXI versions;
  - a value only where no named member explains the difference, listed in the registry's values block with the function that shows it, or with the reason when the patch chooses it.
- A difference in an APOXI class is an APOXI flag (see `AGENTS.md`).
- Change as little firmware state as possible, and access a reused firmware field through a named member.
- A symbol file contains `PROVIDE(<symbol> = <address>);` lines grouped under `/* <section name> */` headings; evidence about the address belongs in Ghidra, not in the file. Thumb functions carry bit 0 in their address; ARM functions and data do not. A symbol points at an entry, never inside a function or at a literal pool.

## Assembler

Assembler cannot be type-checked, so it does only what C++ cannot: change firmware code in place and bridge to the patch.

- Each in-place change is one `PATCH <name>, <address>, <max size>` (code) or `PATCH_DATA` (data, vtable slots) from `patch.inc`, named after what it changes.
- An in-place change stays inside the firmware function it patches: its branches target that function. Logic and decisions happen in C++; the in-place change hands objects and values to it as arguments.
- Where an in-place change must read a firmware field itself, the offset comes from a macro that the C++ code checks against the declaration with `static_assert`.
- Each patch takes its free flash area with one `PATCH_FREE <origin>, <length>` line in its `hooks.S`. Record the area in the tables of `patches/README.md`; areas of patches installed together must not overlap.
- Patch code is out of Thumb `BL` range from the firmware, so Thumb code reaches it through a vtable slot, a long call inside the in-place change, or a `VENEER`, in this order of preference. ARM code reaches it with a plain `B` or `BL`, whose ±32 MB cover the whole flash.
  - A bridge in patch code that an in-place change jumps to may branch back to a point of the same firmware function where its paths join.
  - A long call loads the address from a literal in the same `PATCH` and calls it: `ldr rX, 1f`, `blx rX`, then `.p2align 2` and `1: .word <symbol>`. Start such a `PATCH` at a 4-aligned address, so that the assembler computes the literal offset as the CPU does, and use a register the firmware code does not need afterwards.
  - A veneer goes into firmware code that the same patch made unreachable (for example, a block skipped by a patched branch); show that nothing else reaches that block before using it. `VENEER` takes 12 bytes and is called with `BL`; where only 8 bytes are free, `ARM_VENEER` is called with `BLX`. Patches never share a veneer.
- Macros shared between assembler and C++ live in a header with only preprocessor content, so that the assembler can include it.

## Runtime constraints

- The patch has no RAM of its own: no writable globals, no function-local statics, no static constructors. A header template that keeps a static is called through the firmware's instance (`extern template`).
- The firmware's `operator new` returns `NULL` when the heap is exhausted; the toolchain builds with `-fcheck-new`. Check every `new`, unless the result goes straight into a smart pointer that every receiver checks with `IsValid()`.
- Trace output and debug-only code are removed before a patch is delivered.

## Build and VKP

- A change of a toolchain flag needs a fresh build directory.
- A VKP always carries the old bytes, so that applying it checks the flash and reverting it is possible. Never write a VKP over flash that does not match its old bytes.
- Deliver one VKP that reverts the build on the phone and applies the new one, made with `patches/tools/vkp_combine.py`, with its path and md5. Ask which build is on the phone if it is not known.
