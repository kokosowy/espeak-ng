# eSpeak NG for AROS, MorphOS and AmigaOS 4

An unofficial port of [eSpeak NG](https://github.com/espeak-ng/espeak-ng), which reads text aloud in more than 100 languages, to the successors of the Amiga. It gives
the music player [vUADEk](https://gitlab.com/konrad.kostecki/vuadek) its voice for people who do not see the screen, and works on its own too:

    espeak-ng "Hello from the Amiga"
    espeak-ng -v pl -f text.txt

**[Download](https://github.com/kokosowy/espeak-ng/releases/latest)** the program with all voices, and a static library with headers for other programs ·
[What is different from eSpeak NG](https://github.com/espeak-ng/espeak-ng/compare/master...kokosowy:espeak-ng:amiga)

| System | State |
|---|---|
| AROS (x86_64) | tested in AROS One, in an emulator |
| MorphOS (PowerPC) | tested in MorphOS 3, in an emulator |
| AmigaOS 4 (PowerPC) | built, but nobody has run it yet: reports are very welcome |

The sound goes out through `ahi.device`, so set up AHI first. Missing: MBROLA voices, libsonic, playing in the background.

## Good to know
- The branch `amiga` has the port. `master` is a copy of the original eSpeak NG.
- To build it yourself: [docs/building.md](../docs/building.md), or the script in [tools/amiga](../tools/amiga).
- Corrections that help every big endian computer are offered to the eSpeak NG project.
- **Please report problems of the port [in vUADEk's issues](https://gitlab.com/konrad.kostecki/vuadek/-/issues), not to the eSpeak NG project**: its authors do not support this version.
- The port was made by Konrad Kostecki (Kokos) with the help of an AI (Claude). eSpeak NG is the work of Jonathan Duddington, Reece H. Dunn and many others; licence:
  [GNU GPL, version 3 or later](../COPYING).
- The README of eSpeak NG itself: [README.md](../README.md).
