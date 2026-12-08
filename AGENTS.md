# APOXI SDK

An SDK for building our own code for phones with APOXI firmware with gcc: firmware patches now, applications later. All paths below are relative to the repository root.

## Purpose of these rules

The goal is good code: correct, simple, readable, and built on the firmware's own code. The rules below describe what such code looks like here and why. They are a guide for writing it, not a checklist to pass.

- Never reshape code just to satisfy a rule. If following a rule would make the code worse, write the better code and say why; if the rule itself is wrong, fix the rule.
- When a situation is not covered, do what serves the goal, in the spirit of the nearest rule.

## Repository

```
include/                    APOXI headers, shared by every firmware and configuration
stub/                       headers missing from the APOXI dump, apoxi_gcc.h (forced include for gcc)
libc/                       declarations of the firmware's libc that the compiler does not provide
cmake/                      toolchain.cmake (ABI flags); modules Apoxi (apoxi_target(): firmware, headers, symbols), ApoxiPatch (apoxi_patch())
targets/<fw>/               one firmware: include/apoxi_config.h, include/firmware_config.h, apoxi.ld, layout.snapshot
targets/baseline/           config and layout snapshot of the unmodified 2.10.0 headers
tools/                      layout_snapshot.py
patches/                    in-place patches; rules in patches/AGENTS.md
  include/                  patch.inc (assembler macros); firmware_features.h (registry of firmware flags and values)
  tools/vkp_combine.py      one VKP that reverts the flashed build and applies a new one
  <patch>/                  one patch: CMakeLists.txt, src/, include/, targets/<firmware>/ (hooks.S, firmware.ld)
```

## General

- Change only what the task needs; leave unrelated changes in the worktree as they are.
- Improving existing code to these rules is a separate change, made on request; a task does not restyle code it does not otherwise touch.
- The phone is the owner's device: reading traces or memory and flashing need the owner's permission.
- Report what was verified (build, layout check, phone) and what was not.
- Code, documentation, and commit messages are in English.
- Before working in `patches/`, read `patches/AGENTS.md`.

## Firmware facts

Everything a header or a patch relies on is established from the firmware itself.

- The source of truth is the firmware code and the phone. Pattern matches, old VKPs, xref counts, and neighboring functions only support a conclusion.
- Identify a function by what its code does, never by its position next to other functions or by a name from an old patch.
- Fix a bug at its cause: reproduce it, trace it, find the code path. A change that hides the symptom elsewhere is not a fix.
- Names recovered from the firmware (RTTI, trace strings, asserts) are used exactly. A descriptive name is temporary until the original is known.
- In Ghidra, work from the decompiler: create functions where none exist, and record names, prototypes, and types as you learn them.

## APOXI headers

`include/` serves every firmware. Each firmware is built from its own APOXI version and branch and differs from the 2.10.0 headers in places, so a class is trusted only after it has been checked against the firmware.

### Changing a header

1. Verify the class against the firmware: `sizeof` and member offsets from the constructor (and live RAM, with permission), virtual slots from the vtable, non-virtual functions by their code.
2. If an existing define reproduces the firmware, use it. Otherwise edit the header in `include/`; never copy it.
3. Check the same class in every APOXI firmware you can access and note which ones have the change; name the firmwares you could not check in the report.
4. Put the change under one flag named after it: `#if APOXI_HAS_<FEATURE>` around declarations the firmware adds to the 2.10.0 headers, `#if !APOXI_NO_<FEATURE>` around declarations it lacks. The parts of one change share one flag: a member together with the methods that use it, or the declarations of one feature. Unrelated changes get separate flags even when every checked firmware has them together; a flag that stands for everything a version or branch lacks is a version condition.
5. Register the flag in `include/ApoxiFeatures.hpp`, in this form:
   ```
   // <Class>: <what changed, with offsets>.
   // Headers: <headers touched>.
   // Found: <APOXI version string> (<function and address that proves it>).
   // Confirmed: <version strings where present>.
   // Not in: <version strings where absent>.
   #if !defined(<FLAG>) || (<FLAG> != 0 && <FLAG> != 1)
   #error "<FLAG> must be defined as 0 or 1"
   #endif
   ```
   When a further firmware is checked, add it to `Confirmed:` or `Not in:` of every flag.
6. Define the flag as 0 or 1 in `targets/<fw>/include/apoxi_config.h` of every target, from that firmware's evidence, and as 0 in `targets/baseline/include/apoxi_config.h`.
7. Run `tools/layout_snapshot.py check` and build everything that uses the headers. The changed classes may differ only in the targets that set the flag; in the baseline and the other targets no existing class may change. Review the snapshot diff, run `layout_snapshot.py update`, and commit the snapshots with the header change.

### Layout snapshots

- Every build runs `tools/layout_snapshot.py check`, which compares the layout of every APOXI class our code includes with `targets/<fw>/layout.snapshot` and `targets/baseline/layout.snapshot`.
- Including an APOXI header that no code used before adds its classes: review the diff, run `layout_snapshot.py update`, and commit the snapshots with the change.

### Stubs

- `stub/` holds only headers that `include/` lacks. It is searched before `include/`, so a stub with the name of an existing header would silently replace it.

### The edit itself

- Never add a condition on an APOXI version or branch: APOXI is a tree of project branches with selectively ported changes, so a version number orders nothing. The `APOXI_COMPAT_*` conditions of the original headers stay as they are.
- Keep the original declaration for configurations without the change. An unconditional change is allowed only where the header contradicts APOXI 2.10.0 itself (its documentation or its own inline code).
- Every member gets its real purpose, type, and name; a parameter gets the name from the APOXI documentation, or a descriptive one. No `unk`, `reserved`, or placeholder members. A member the firmware only writes is `m_unused` (`m_unused_<offset>` if a class has several), with the evidence in the flag registry.
- The edit must be indistinguishable from the surrounding header code: indentation, brace and `*`/`&` placement, naming. No comments; the evidence lives in the flag registry.

## Code style

These rules apply to all code in the repository except the APOXI headers in `include/`, which follow their own style.

### General

- Indent with tabs; at most 120 columns per line.
- Code explains itself through names, types, and structure, so it has no comments. If code seems to need one, improve the names, types, or order instead.
- One file has one responsibility. A class lives in its own pair of files named exactly after it: `PfeFile.h` and `PfeFile.cpp`; a firmware class we declare gets its own `.h` the same way (`LcObexApp.h`).
- Other files are named in lower_snake_case after what they do (`folder_listing.cpp`). A CMake module is named like CMake's own modules, so that it is used as `include(ApoxiPatch)`.
- Our headers use `.h`; `.hpp` belongs to the APOXI headers in `include/`.

### Functions

- A function should make the code easier to understand: it removes real duplication, or it gives a piece of logic a name and a contract. A function that only returns a member, forwards its arguments, casts, or wraps one call adds a jump for the reader and hides what is called; write that at the call site.
- Entry points required by an ABI (functions called from assembler, vtable slots, overrides) exist because of that ABI and may be as small as it allows.
- The name states what the function does, including side effects.
- Do not repeat a check the callee already performs.
- Prefer the simplest code that works: no speculative abstractions, no dead paths. Simplicity never excuses a leak, missing error handling, or an ABI mismatch.

### C++ naming

| Kind | Style | Example |
|---|---|---|
| class, struct, enum, typedef | PascalCase | `PfeFile`, `PfeNode` |
| function, method | PascalCase | `Resolve`, `GetStorageDeviceId` |
| enumerator | PascalCase, inside its class or prefixed with its type | `PfeNode::Folder`, `FsModePcSuite` |
| constant, macro | UPPER_SNAKE_CASE | `MAX_FILES`, `FOLDER_ROOT` |
| class data member | `m_` + snake_case | `m_node` |
| struct field, parameter, local | snake_case | `folder`, `bytes_read` |
| `extern "C"` function | snake_case with subsystem prefix | `fs_on_connect` |

- A name declared in a header carries the prefix of its subsystem (`Pfe`, `Fs`). Names used in one file live in an anonymous namespace without a prefix.
- Firmware names (classes, functions, members, data) are kept exactly as the firmware has them; overrides keep the base method name.

### C++ language

- C++11, no exceptions, no RTTI.
- Declarations of firmware code and data (APOXI and firmware classes, functions, structures shared with the firmware) and overrides of firmware methods use the firmware's types exactly: `BOOLEAN`, `INT`, `UINT8`…`UINT32`, `WCHAR`. A firmware truth value is `BOOLEAN`, never `bool`: the firmware may return any nonzero value as true.
- Our own code uses standard C++: `<stdint.h>` types, `bool`, `int`, `wchar_t`, `nullptr`.
- Output parameters are references, unless a firmware signature uses a pointer.
- No C-style casts and no `const_cast`. Use the right type, or `static_cast` where a conversion is needed; `reinterpret_cast` only to view raw firmware memory as a declared type.
- Constants are `const` objects; a constant shared with assembler is a macro in a header that the assembler includes. Each `enum` is named and covers one set of values.
- `extern "C"` only for symbols referenced from assembler and for firmware symbols without C++ mangling.

### C++ formatting

- In a class, access specifiers one level, members two; `case` one level inside `switch`.
- Opening braces stay on the line that opens the block.
- A one-statement method may stay on one line inside its class; any other function body goes on its own lines.
- An `if` without braces has one statement and no `else`; if there is an `else`, every branch has braces.
- Prefer early returns. Split a condition where its parts are different failures with different responses; keep one check as one condition.
- Every `#define` on one line.

## Review and commit

- Build a project in `build/` next to its `CMakeLists.txt` (`cmake -S patches/obex-ftp -B patches/obex-ftp/build`); `build/` is ignored by git, and nothing from it is committed.
- Before reporting a change as done: read every changed file and the whole diff (behavior first, then style), run `git diff --check`, and build with no warnings from the repository's own code outside `include/`.
- Commit only after the user approves that commit.
- Commit message: one line, `<area>: <lowercase imperative summary>`, at most 60 characters. `<area>` is the top-level directory or the patch (`include`, `obex-ftp`, `targets/705PVA58`, `tools`). One logical change per commit; the last commit of a series builds, the commits before it need not.

## Documentation

Documentation is for a developer who knows phones and C++ but not this repository. It should answer their question in the time it takes to glance at it.

- Write what the reader cannot get from the code or the build files: what a part is for, how to use it, its limits, and the reasons behind decisions. Point to code, build files, and `AGENTS.md` instead of retelling them; a retelling goes stale and doubles the reading.
- Every sentence earns its place by telling the reader something they need. Leave out introductions, closing summaries, restatements, and hedging. When a command, a path, or a table says it, use that instead of prose.
- Write plain English the way an experienced engineer writes to a colleague: short sentences, concrete words, active voice, one idea per sentence. Stock phrases and inflated words ("it is worth noting", "leverage", "seamless", "robust", "comprehensive") signal filler; say the concrete thing or nothing.
- Shape the text for scanning. A heading names the question the section answers; parallel items go in a list, items with the same fields in a table, commands and paths in code blocks. Formatting that does not help a reader find or compare something (bold for emphasis, one-line sections, deep nesting, decoration) makes the page harder to read.
- Keep each fact in one place and link to it.
- When code changes what a document says, update the document in the same change.
- Never break a Markdown sentence across lines.
- Name a firmware function with its address in lower-case hex without `0x` and without the Thumb bit: `LcObexApp::PcPutDataMsgReceived (a0fb62a0)`.
