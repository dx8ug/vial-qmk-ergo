#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.12"
# dependencies = ["PyQt5", "simpleeval", "keyboard", "certifi"]
# ///
"""Back up and restore the HPD v2 layout over USB, without the Vial app (macOS).

  uv run --script util/hpd_layout.py backup  <file.vil>
  uv run --script util/hpd_layout.py restore <file.vil>
"""

import argparse
import ctypes
import json
import struct
import subprocess
import sys
import time
import types
from pathlib import Path

VID, PID = 0xE126, 0x0051
RAW_USAGE_PAGE, RAW_USAGE = 0xFF60, 0x61
HIDAPI = "/opt/homebrew/lib/libhidapi.dylib"  # brew install hidapi

# The .vil format has no specification, so the Vial sources read and write it.
VIAL_GUI = "https://github.com/vial-kb/vial-gui"
VIAL_GUI_COMMIT = "aef8222a2d0429a183b2ed692d5f9efcfd383f08"
VIAL_GUI_DIR = Path.home() / ".cache/hpd_layout" / f"vial-gui-{VIAL_GUI_COMMIT}"

READ_VIA = {0x01, 0x02, 0x08, 0x0C, 0x0D, 0x0E, 0x11, 0x12}
READ_VIAL = {0x00, 0x01, 0x02, 0x03, 0x05, 0x09, 0x0A}
READ_DYNAMIC_ENTRY = {0, 1, 3, 5, 7}
VIAL_PREFIX, VIAL_SETTING_GET, VIAL_SETTING_SET, VIAL_DYNAMIC_ENTRY = 0xFE, 0x0A, 0x0B, 0x0D
PUSHED_FRAMES = {0xCC, 0xDD}  # _RELAY_FROM_DEVICE and _HID_KB_STATE in hid.c

UNLOCK_TIMEOUT_S = 90


class HidDeviceInfo(ctypes.Structure):
    pass


HidDeviceInfo._fields_ = [
    ("path", ctypes.c_char_p),
    ("vendor_id", ctypes.c_ushort),
    ("product_id", ctypes.c_ushort),
    ("serial_number", ctypes.c_wchar_p),
    ("release_number", ctypes.c_ushort),
    ("manufacturer", ctypes.c_wchar_p),
    ("product", ctypes.c_wchar_p),
    ("usage_page", ctypes.c_ushort),
    ("usage", ctypes.c_ushort),
    ("interface_number", ctypes.c_int),
    ("next", ctypes.POINTER(HidDeviceInfo)),
    ("bus_type", ctypes.c_int),
]


def load_hidapi():
    lib = ctypes.CDLL(HIDAPI)
    lib.hid_enumerate.restype = ctypes.POINTER(HidDeviceInfo)
    lib.hid_open_path.restype = ctypes.c_void_p
    lib.hid_open_path.argtypes = [ctypes.c_char_p]
    lib.hid_write.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_size_t]
    lib.hid_read_timeout.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_size_t, ctypes.c_int]
    lib.hid_init()
    # qmk-hid-host keeps the same interface open. An exclusive open would cut it off.
    lib.hid_darwin_set_open_exclusive(0)
    return lib


class Device:
    """The part of the hidapi device interface that the Vial sources call."""

    def __init__(self, lib, writable):
        paths = []
        info = lib.hid_enumerate(VID, PID)
        while info:
            if (info.contents.usage_page, info.contents.usage) == (RAW_USAGE_PAGE, RAW_USAGE):
                paths.append(info.contents.path)
            info = info.contents.next
        if len(paths) != 1:
            sys.exit(f"Expected one HPD v2, found {len(paths)}")
        self.lib = lib
        self.writable = writable
        self.handle = lib.hid_open_path(paths[0])
        if not self.handle:
            sys.exit("Cannot open the keyboard")

    def write(self, data):
        command = data[1:]
        is_read = command[0] in READ_VIA or (
            command[0] == VIAL_PREFIX
            and (command[1] in READ_VIAL or (command[1] == VIAL_DYNAMIC_ENTRY and command[2] in READ_DYNAMIC_ENTRY))
        )
        if not is_read and not self.writable:
            sys.exit(f"Refused a write command during a backup: {command[:4].hex()}")
        return self.lib.hid_write(self.handle, bytes(data), len(data))

    def read(self, length, timeout_ms=0):
        while True:
            buffer = ctypes.create_string_buffer(length)
            received = self.lib.hid_read_timeout(self.handle, buffer, length, timeout_ms)
            report = buffer.raw[: max(received, 0)]
            # The keyboard pushes these frames at any moment, also between a request and its reply.
            if len(report) == 32 and report[0] in PUSHED_FRAMES and not any(report[3:]):
                continue
            return report


def load_vial():
    if not VIAL_GUI_DIR.exists():
        subprocess.run(["git", "clone", "-q", VIAL_GUI, str(VIAL_GUI_DIR)], check=True)
    subprocess.run(["git", "checkout", "-q", "--detach", VIAL_GUI_COMMIT], cwd=VIAL_GUI_DIR, check=True)

    # Vial imports its own hidapi build at start. Device replaces it here.
    hid = types.ModuleType("hid")
    hid.device, hid.enumerate = None, lambda *args: []
    sys.modules["hid"] = hid
    sys.path.insert(0, str(VIAL_GUI_DIR / "src/main/python"))

    from editor.qmk_settings import QmkSettings
    from protocol.keyboard_comm import Keyboard
    from unlocker import Unlocker

    resources = VIAL_GUI_DIR / "src/main/resources/base"
    QmkSettings.initialize(types.SimpleNamespace(get_resource=lambda name: str(resources / name)))
    Unlocker.unlock = staticmethod(unlock)
    return Keyboard, QmkSettings


def unlock(keyboard):
    if keyboard.get_unlock_status():
        return
    print(f"Hold these keys (row, column) for 3 seconds: {keyboard.get_unlock_keys()}", flush=True)
    keyboard.unlock_start()
    deadline = time.monotonic() + UNLOCK_TIMEOUT_S
    while time.monotonic() < deadline:
        if keyboard.unlock_poll()[0]:
            print("Unlocked, release the keys", flush=True)
            return
        time.sleep(0.1)
    sys.exit("The keyboard was not unlocked, nothing was written")


def lock(keyboard):
    try:
        keyboard.lock()
        # The firmware ignores the lock command while it waits for the unlock keys.
        locked = not keyboard.get_unlock_status() and not keyboard.get_unlock_in_progress()
    except RuntimeError:
        locked = False
    if not locked:
        print("The keyboard is not locked, replug it", file=sys.stderr)


def read_keyboard(device, Keyboard):
    keyboard = Keyboard(device)
    keyboard.reload()
    # Vial knows only the stock QMK settings. The keyboard describes its own ones in the definition.
    fields = [field for tab in keyboard.definition["settings"] for field in tab["fields"]]
    # The definition omits the auto mouse settings. Their sizes come from qmk_settings_t.
    fields += [{"qsid": qsid, "width": width} for qsid, width in ((30, 1), (31, 1), (32, 2), (33, 1))]
    keyboard.setting_widths = {}
    for field in fields:
        qsid = field["qsid"]
        if qsid not in keyboard.supported_settings or qsid in keyboard.settings:
            continue
        width = field.get("width", 1)
        reply = keyboard.usb_send(device, struct.pack("<BBH", VIAL_PREFIX, VIAL_SETTING_GET, qsid), retries=20)
        if reply[0] != 0:
            sys.exit(f"The keyboard did not return setting {qsid}")
        keyboard.setting_widths[qsid] = width
        keyboard.settings[qsid] = int.from_bytes(reply[1 : 1 + width], "little")
    return keyboard


def snapshot(device, Keyboard):
    return json.loads(read_keyboard(device, Keyboard).save_layout())


def differences(expected, actual):
    found = [key for key in expected if key != "settings" and expected[key] != actual.get(key)]
    for qsid, value in expected["settings"].items():
        if actual["settings"].get(qsid) != value:
            found.append(f"setting {qsid}: expected {value}, got {actual['settings'].get(qsid)}")
    return found


def backup(device, path, Keyboard):
    first, second = snapshot(device, Keyboard), snapshot(device, Keyboard)
    if first != second:
        sys.exit("Two reads differ, the backup is not saved")
    with open(path, "x") as file:
        json.dump(first, file)
    print(f"Saved {path}")


def restore(device, path, Keyboard, QmkSettings):
    expected = json.loads(Path(path).read_text())
    keyboard = read_keyboard(device, Keyboard)
    if keyboard.keyboard_id != expected["uid"]:
        sys.exit("The backup belongs to another keyboard")
    settings = {}
    for key, value in expected["settings"].items():
        qsid = int(key)
        if keyboard.settings.get(qsid) == value:
            continue
        if QmkSettings.is_qsid_supported(qsid):
            settings[qsid] = QmkSettings.qsid_serialize(qsid, value)
        elif qsid in keyboard.setting_widths:
            settings[qsid] = value.to_bytes(keyboard.setting_widths[qsid], "little")

    try:
        # A locked keyboard silently ignores macros and QK_BOOT.
        unlock(keyboard)
        keyboard.restore_layout(json.dumps({**expected, "settings": {}}).encode())
        for qsid, raw in settings.items():
            keyboard.usb_send(device, struct.pack("<BBH", VIAL_PREFIX, VIAL_SETTING_SET, qsid) + raw, retries=20)
    finally:
        lock(keyboard)

    mismatches = differences(expected, snapshot(device, Keyboard))
    if mismatches:
        sys.exit("The keyboard differs from the backup:\n" + "\n".join(mismatches))
    print("Restored, the keyboard matches the backup")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=["backup", "restore"])
    parser.add_argument("file")
    args = parser.parse_args()

    Keyboard, QmkSettings = load_vial()
    device = Device(load_hidapi(), writable=args.command == "restore")
    if args.command == "backup":
        backup(device, args.file, Keyboard)
    else:
        restore(device, args.file, Keyboard, QmkSettings)


if __name__ == "__main__":
    main()
