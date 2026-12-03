# APOXI SDK

SDK for developing applications and firmware patches for phones based on APOXI.

## Tools

| Tool | Used for |
|---|---|
| [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) 14.2 | compiler (`arm-none-eabi-gcc`) |
| CMake 3.20 or newer | build |
| Python 3, `llvm-dwarfdump` | layout snapshots of APOXI classes |
| [elf2vkp](https://github.com/siemens-mobile-hacks/elf2vkp) | VKP files of firmware patches |
| [ptr89](https://github.com/siemens-mobile-hacks/ptr89) | searching a fullflash for references and patterns |
| [apoxi-tool](https://github.com/siemens-mobile-hacks/apoxi-tool) | reading the memory of a phone |

## AI-assisted contributions

We are not against AI. We are against vibe coding, AI slop, and attempts to offload engineering work to a model. This project prioritizes quality, not development speed or results at any cost.

1. **Do not use AI-generated text in human-to-human communication.**

   Write comments, discussions, PR descriptions, and responses to reviewers yourself.

2. **Do not let AI submit PRs or commits.**

   The author must always be a human who has personally reviewed the changes and takes responsibility for them.

3. **Do not submit code primarily designed or written by AI.**

   Architecture, algorithms, code organization, and the final implementation must be decided by a human. AI may only be used as an auxiliary tool.

4. **You must understand all the code you submit.**

   You must be able to explain every change, justify your decisions, and fix any problems yourself. If you do not understand the code, open a feature request instead of a PR.

5. **Code must be simple, clear, and tested.**

   Follow KISS, the project's coding style, and its existing architecture. Do not introduce unnecessary abstractions, dependencies, or untested changes.

AI slop PRs will be closed without review.
