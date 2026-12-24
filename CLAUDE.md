# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Overview

This fork of [ergohaven/vial-qmk](https://github.com/ergohaven/vial-qmk) (QMK + Vial) maintains firmware for one keyboard: **HPD v2 with the encoder and trackball modules**, target `ergohaven/hpd/rev2:v2_enc_ball_owner`. The other boards in the tree come from upstream and are not maintained here.

## Hard Rules

- **NEVER push to `upstream`** (`github.com/ergohaven/vial-qmk`). It is read-only — pull/fetch only. The remote has `no_push` set as a safety net, but do not try to circumvent it (no `--repo`, no temporary URL swap, no `set-url`). All pushes go to `origin` only.

## Upstream

- Work on the branch `hpd-4.2.0`. It starts at the upstream release 4.2.0 (`f6d3d4d50d`), the last official release with HPD v2. The branch `ergohaven` holds the previous firmware on the 4.0.4 base.
- Upstream retired HPD v2 in `35a8ffe2d6` (2026-11-25): its sources moved from `keyboards/` to `archive/` on `upstream/main`, and the archive README there rules out a build against the current shared code. Take a useful upstream fix as a cherry-pick: a merge of `upstream/main` moves this keyboard to the archive too.
- The last unreleased HPD v2 sources are `7c2ac25ef6` plus the patch `archive/ergohaven/hpd/source-snapshots/1abe7b2ef89b.patch` on `upstream/main`. They add encoder step and interval settings.

## Fork changes on top of 4.2.0

- **HID state reporting**: `hid.c`, `hid.h`, `ergohaven_main.c`. See [HID protocol](#hid-protocol).
- **Bilateral combinations** (home row mods): `quantum/action.c`, enabled in `hpd/rev2/config.h`, described in `docs/tap_hold.md`.
- **Layout backup tool**: `util/hpd_layout.py`.
- **Owner layout**: `keyboards/ergohaven/hpd/keymaps/v2_enc_ball_owner`. See [Layout](#layout). The keymap takes its config, rules and Vial definition from the stock `v2_enc_ball`, which stays as upstream ships it.

## Working Tree

Sparse-checkout (cone mode) limits `keyboards/` to `keyboards/ergohaven/` and `layouts/` to `layouts/default/`. This is the permanent setup, not a temporary filter.

## Build and flash

1. Build once, and keep a copy in `firmware/`, which git ignores. Its name carries the version and the build time. `EH_PRINFO` types the same build time, so the owner can match a file to the keyboard. The last command keeps the 5 newest files as the flash history, so run this block only for a build that you are going to flash:

```bash
fw=ergohaven_hpd_rev2_v2_enc_ball_owner
v() { sed -n "s/^#define $1 \"\(.*\)\"/\1/p" .build/obj_$fw/src/version.h; }
qmk compile -kb ergohaven/hpd/rev2 -km v2_enc_ball_owner &&
out=firmware/${fw}_$(v QMK_VERSION | sed 's/-dirty$//')_$(v QMK_BUILDDATE | tr -d :).uf2 &&
mkdir -p firmware && cp "$fw.uf2" "$out" && echo "$out" &&
ls -t firmware/*.uf2 | tail -n +6 | xargs rm -f
```

2. Run `qmk flash <that file>` in the background. It waits up to 10 minutes for the `RPI-RP2` drive and writes the file.
3. Ask the owner to press `QK_BOOT`: hold the right `Backspace` and press the top outer corner key of the right half. Only the half with the USB cable enters the bootloader. If the key does not work, the owner double-presses `Reset` on that half.
4. Wait until the command ends. Ask the owner to move the cable to the other half, then repeat steps 2 and 3 with the same file.

- Give `qmk flash` the file, not `-kb` and `-km`: with those it builds again, and the halves get different builds.
- Every build gets a random `BUILD_ID`, so the first boot of a new build resets the memory to the layout in the code. A trial in Vial that is not in the code is lost. Back up before the flash and compare after it, see [Layout](#layout).
- Holding the outer top corner key while a half is plugged in also enters the bootloader. It resets the memory too, even when no file is written.

## Layout

The source of truth is `keymap.c` of `v2_enc_ball_owner`. Vial is for trials without a flash. To move a trial into the code:

1. Back up the keyboard. The command only reads:

```bash
uv run --script util/hpd_layout.py backup ~/keyboard-firmware/layouts/hpd_vNN.vil
```

2. Move the difference from the previous backup into `keymap.c`. Layers and the encoder are in `keymaps` and `encoder_map`. The tables below them hold the macros, tap dances, combos, alt repeat keys and settings. The first boot writes these tables, because a reset fills them with stock values. A key override has no table yet.
3. Keep a macro with text out of the code: the repository is public. The flash erases such a macro, and only `restore` brings it back. Tell the owner its number before the flash.
4. Build, and let the owner flash both halves.
5. Back up again to a new file and compare. A `.vil` file is one line of JSON, so `cmp` stops at the first difference and hides the rest. The move is complete when the macros from step 3 are the only difference:

```bash
cd ~/keyboard-firmware/layouts && ls old.vil new.vil && diff <(python3 -m json.tool old.vil) <(python3 -m json.tool new.vil)
```

- The reset button of the Vial settings tab writes the stock settings, not the ones from the code.
- `restore <file.vil>` loads a backup without a build. It writes to the keyboard: ask the owner first. It waits up to 90 seconds until the owner holds the two unlock keys, so tell the owner to hold them before you start it.
- A `.vil` file does not store layer names. A setting can change its meaning between firmware versions: 4.2.0 made LED timeout (317) an index instead of minutes and split scroll inversion (124) by axis. After a restore from an older firmware, check the settings that the tool reports.

## HID protocol

Raw HID, 32-byte reports, first byte is the type. The enums in `keyboards/ergohaven/hid.c` are the contract. The other side is two sibling repositories: `../qmk-hid-host` talks to the keyboard and serves a WebSocket to `../qmk-hid-stream-deck`. Change the protocol in the firmware and in `qmk-hid-host` together.

- **Host to keyboard**: time, volume, input language and media (`0xAA`-`0xAF`). HPD v2 has no display and uses only the language (`_LAYOUT`), which sets the RuEn state.
- **`_HID_HELLO` (`0xBB`)**: the host sends it on connect with `data[2] == 1`, which forces a full state resync, then every 30 s with `data[2] == 0`, which only refreshes the 75 s `is_hid_active()` window. Upstream uses `0xBB` for media titles on SM62, so the handler is compiled out there.
- **`_HID_KB_STATE` (`0xDD`)**: the keyboard pushes layer, language, mac mode and RuEn layout on each change. Stock upstream firmware lacks it, and the Stream Deck keys stay empty.
- **`_RELAY_FROM_DEVICE` (`0xCC`)**: the keyboard pushes the pointing mode on each change.
- Both pushed types can arrive between a Vial request and its reply. Code that reads Vial replies has to skip them.
- `EH_FORCE_SPLIT_HID_SYNC` is on for this keymap, so the slave half also gets the HELLO and runs `housekeeping_task_hid`. Keep the `is_keyboard_master()` check there.

## Shared Ergohaven code (`keyboards/ergohaven/`)

- `ergohaven_main.c`: key processing, housekeeping, settings sync between the halves.
- `src/eh_pointing.c`: trackball modes, scroll, auto mouse layer.
- `src/eh_ruen.c`: Russian/English input. It tracks the OS language and remaps `LG_*` keycodes.
- `src/eh_settings.c` with `src/json/settings_*.json`: settings that Vial shows. The keyboard sends their description to the host.
- Code under `KEYBOARD_ergohaven_sm62` and `EH_HAS_DISPLAY` is not compiled for HPD v2.
