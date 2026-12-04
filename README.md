<!-- unleashedapi -->
<p align="center">
  <a href="https://unleashedapi.com/?utm_source=github&utm_medium=readme&utm_campaign=stonedmodder&utm_content=ezBasic">
    <img src="https://raw.githubusercontent.com/StonedModder/unleashedapi/main/assets/banner.png" alt="UnleashedAPI — uncensored OpenAI-compatible AI API. Free to start." width="100%">
  </a><br>
  <a href="https://unleashedapi.com/?utm_source=github&utm_medium=readme&utm_campaign=stonedmodder&utm_content=ezBasic"><strong>UnleashedAPI</strong></a> — uncensored OpenAI-compatible models. Free to start, no prompt logging.
</p>

# ezBasic

A Plutonium-based Nintendo Switch homebrew app that exposes the console as a USB HID keyboard and types an embedded SmileBASIC bootstrap into a connected USB host. The bootstrap is bundled in RomFS; users do not select or edit a file on the console.

## SmileBASIC 4 Demo 4.4.6

This fork retains upstream PR #5 (merged November 14, 2026). It targets the original compatible demo; the displayed version alone does not establish vulnerability. The USB keyboard only transmits text, and cannot confirm that SmileBASIC received it correctly. Inspect the entire program before saving or running it. Start with an empty editor, including after a failed transfer. This build does not verify the target firmware, blacklist status, or exploit safety. Running the subsequent filesystem exploit can permanently damage a console; no hardware validation is claimed here.

## Features

- Conservative USB keyboard pacing: 35 ms key hold and 75 ms release interval by default. USB success is not target-side text verification.

- Bundled `romfs/bootstrap.bas`, based on the `kurumuz/ns2jb` fork.
- Strips leading BASIC comment and blank lines before typing.
- Preflights the payload against the supported keyboard mapping before sending any keystrokes.
- Waits for USB host configuration and HID report-descriptor acknowledgement before enabling typing.
- Shows typing progress and completion; **B** cancels and **+** exits.

## Install and use

1. Download the `ezBasic-demo` artifact from a successful [Build ezBasic workflow](https://github.com/kbdfh98uv/ezBasic/actions). Extract the archive. Do not use the upstream October v1.0.0 binary for the demo.
2. Copy it to `/switch/ezBasic/ezBasic.nro` on the Switch SD card.
3. Connect the Switch to the target device with a USB data cable. The Switch acts as the USB device; the connected target must be the USB host.
4. Launch ezBasic from the Homebrew Menu. Close other apps that use `usb:ds` (for example, USB/MTP file-transfer apps) if the keyboard does not become ready.
5. Focus the appropriate text-entry field on the target. Wait for **USB ready**, then press **A** to type.

### Save command (demo only)

After the full bootstrap has been typed and checked in the editor, switch the target to Direct mode with a blank command prompt. Press **Y** in ezBasic (main or completion screen) to type the demo save command only. It does not send Enter: review the entire command on the target before submitting manually. Do not use A to send the bootstrap again into an existing program. A cancelled or interrupted transfer may leave partial text; clear that text before retrying. USB transmission is not proof that the target accepted or saved the text.

Test a short input and confirm the target's keyboard layout before using a full bootstrap. ezBasic does not verify that the target accepted the text.

## Build

Build with devkitPro, devkitA64, libnx, Plutonium's Switch dependencies, and `make` installed. From the project root in the devkitPro shell:

```sh
export DEVKITPRO=/opt/devkitpro
make -C Plutonium/Plutonium
make -j4
```

The output is `ezBasic.nro`. The NACP metadata uses title `ezBasic`, author `StonedModder`, version `1.0.3`. The automated build packages the NRO and a SHA-256 checksum after the existing host tests pass.

### Host tests

```sh
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude \
  tests/asset_smoke.cpp source/RomfsBootstrap.cpp source/Utils.cpp source/HidEncode.cpp \
  -o build/asset_smoke
./build/asset_smoke romfs/bootstrap.bas

g++ -std=c++17 -Wall -Wextra -Werror -Itests/mock -Iinclude \
  tests/typing_engine_usb.cpp source/TypingEngine.cpp source/HidEncode.cpp \
  -o build/typing_engine_usb
./build/typing_engine_usb
```

The USB simulator covers descriptor/status acknowledgement, reset recovery, DMA alignment, speed-specific descriptors, and HID report completion. It mocks `usb:ds`; it is not a substitute for testing on a Switch and a connected USB host.

### Updating the embedded payload

Replace `romfs/bootstrap.bas` with an authorized updated payload, then run `make`. The Makefile tracks this file as an NRO dependency, so no C++ changes are needed to refresh the asset.

## Credits and licensing

See [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md) for upstream credits, included dependency notices, and the licensing status of the embedded bootstrap. The original ezBasic source has no separate license grant in this repository; third-party licenses do not apply to the original ezBasic code.
