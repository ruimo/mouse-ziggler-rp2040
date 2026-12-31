# Mouse Jiggler (for RP2040-USB 4MB board)

[![Build UF2](https://github.com/ruimo/mouse-ziggler-rp2040/actions/workflows/build.yml/badge.svg)](https://github.com/ruimo/mouse-ziggler-rp2040/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/ruimo/mouse-ziggler-rp2040)](https://github.com/ruimo/mouse-ziggler-rp2040/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/ruimo/mouse-ziggler-rp2040/total)](https://github.com/ruimo/mouse-ziggler-rp2040/releases)

[日本語](README.md)

Self-built mouse jiggler firmware for the [RP2040-USB mini development board (4MB version)](https://www.aliexpress.com/item/1005013005192659.html) sold on AliExpress.

![RP2040-USB mini development board](board.jpg)

## Behavior

- Acts only as a USB HID mouse. It is not a keyboard, serial port, or storage device.
- 5 seconds after insertion, and then at random intervals of 25-45 seconds, it moves the cursor 1 pixel to the right and back 1 pixel to the left after 150 ms. Net movement is zero; it never sends clicks or wheel events.
- Pressing the BOOT button toggles pause/resume, so you can stop it without unplugging.
- On boards where the onboard LED is wired to GP25, the LED is on while running and off while paused (on other boards it simply does not light).
- It appears as device name "Mouse Jiggler (self-built)", manufacturer "ruimo". It does not pretend to be a commercial product.

The source is just two files, `main.c` and `usb_descriptors.c`. There is no other I/O or communication.

## Flashing

1. Hold the BOOT button while plugging it into your PC; a drive named `RPI-RP2` appears.
2. Copy `mouse_jiggler.uf2` onto that drive.
3. It reboots automatically and is recognized as a mouse. If the cursor moves 1 pixel back and forth after 5 seconds, it worked.

Note: this does not work on RP2350 boards (it is for RP2040). Verified on real hardware (RP2040-USB 4MB) on 2026-12-31: flashing, and MotionNotify events about 150 ms apart in `xev`.

## Building (GitHub Actions)

Pushing to `main`, opening a pull request, or running the workflow manually (workflow_dispatch) builds the firmware in Docker on GitHub Actions. The resulting `mouse_jiggler.uf2` is available as the `mouse_jiggler-uf2` artifact on the run page in the Actions tab (artifacts expire after a while).

### Publishing to Releases

Pushing a `v*` tag such as `v0.1.0` runs the same workflow and attaches `mouse_jiggler.uf2` to the GitHub Release for that tag, creating the release if needed.

```sh
git tag v0.2.0
git push origin v0.2.0
```

Published UF2 files are available from [Releases](https://github.com/ruimo/mouse-ziggler-rp2040/releases).

## Building locally (Docker)

Everything runs inside Docker; no compiler needs to be installed on the host.

```sh
sh build.sh
```

The first run takes a few minutes to build the image (fetching Pico SDK 2.1.1 + TinyUSB + Arm toolchain + picotool). When it finishes, `out/mouse_jiggler.uf2` is created. Later runs are faster thanks to caching.

To do it manually:

```sh
docker build -t mouse-jiggler-build .
mkdir -p out
docker run --rm --user "$(id -u):$(id -g)" -v "$PWD:/src:ro" -v "$PWD/out:/out" mouse-jiggler-build
```

Boot stage 2 uses the generic `boot2_generic_03h` so the board boots even if the clone board's flash chip is not Winbond (configured in the Dockerfile).

SHA-256 of the distributed `mouse_jiggler.uf2`:
`f4ecb17d42bfd66dc1d1385920b022c4231a886077b0ae186b83baf474838a94`

## Case

Uses [RP2040 USB shell](https://www.printables.com/model/1179418-rp2040-usb-shell) by [grohn3d](https://www.printables.com/@grohn3d) (both halves of the two-part case are provided as separate files). My board is 18 mm wide, slightly wider than the original 17 mm design, so I widened the case by 1 mm before printing.

License: [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) (Attribution-NonCommercial-ShareAlike)
