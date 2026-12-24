#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0
# Copyright (C) 2026 Bardia Moshiri <bardia@furilabs.com>

import argparse
import os
import sys

from gi.repository import Gio, GLib

BUS_NAME = "io.FuriOS.USBConfig"
OBJECT_PATH = "/io/FuriOS/USBConfig"
INTERFACE = "io.FuriOS.USBConfig"
PROPERTIES = "org.freedesktop.DBus.Properties"

SETTERS = {
    "SetUSBMode": ("none", "mtp", "rndis", "accessory", "acm", "acm,rndis", "meta"),
    "SetPowerRole": ("source", "sink"),
    "SetDataRole": ("host", "device"),
    "SetPreferredRole": ("source", "sink", "none"),
    "SetVCONNSource": ("yes", "no"),
}

PROPERTY_NAMES = (
    "CurrentState",
    "MountedFile",
    "SupportedUSBModes",
    "PowerRole",
    "DataRole",
    "PreferredRole",
    "VCONNSource",
)

class USBConfig:
    def __init__(self):
        self.bus = Gio.bus_get_sync(Gio.BusType.SYSTEM, None)

    def call(self, interface, method, signature, arguments, reply_type="()"):
        return self.bus.call_sync(
            BUS_NAME,
            OBJECT_PATH,
            interface,
            method,
            GLib.Variant(signature, arguments),
            GLib.VariantType.new(reply_type),
            Gio.DBusCallFlags.NONE,
            -1,
            None,
        ).unpack()

    def status(self):
        values = self.call(
            PROPERTIES, "GetAll", "(s)", (INTERFACE,), "(a{sv})"
        )[0]

        properties = dict.fromkeys(PROPERTY_NAMES)
        properties.update(values)

        for name, value in properties.items():
            if value is None:
                value = "(unavailable)"
            elif isinstance(value, list):
                value = ", ".join(value)
            elif value == "":
                value = "(empty)"

            print(f"{name}: {value}")

def main():
    parser = argparse.ArgumentParser(
        description="Control the USB configuration daemon."
    )

    commands = parser.add_subparsers(dest="command", required=True)

    commands.add_parser("status", help="Show all USB properties")

    for method, choices in SETTERS.items():
        subparser = commands.add_parser(method)
        subparser.add_argument("mode", choices=choices)

    mount = commands.add_parser("MountFile", help="Expose an image file over USB")
    mount.add_argument("path", help="Path to the image file")
    mount.add_argument("--cdrom", action="store_true",
                       help="Emulate a CD-ROM")
    mount.add_argument("--readonly", "--read-only", action="store_true",
                       help="Expose the image as read-only")
    mount.add_argument("--force-configfs", action="store_true",
                       help="Force the configfs backend")
    mount.add_argument("--force-usbgadget", action="store_true",
                       help="Force the legacy USB gadget backend")

    commands.add_parser("UnmountFile", help="Stop exposing the mounted image")

    args = parser.parse_args(sys.argv[1:] or ["status"])

    try:
        usb = USBConfig()

        if args.command == "status":
            usb.status()
            return 0

        if args.command in SETTERS:
            signature = "(s)"
            arguments = (args.mode,)
        elif args.command == "MountFile":
            signature = "(sbbbb)"
            arguments = (
                os.path.abspath(os.path.expanduser(args.path)),
                args.cdrom,
                args.readonly,
                args.force_configfs,
                args.force_usbgadget,
            )
        else:
            signature = "()"
            arguments = ()

        usb.call(INTERFACE, args.command, signature, arguments)
    except GLib.Error as error:
        print(f"Error: {error.message}", file=sys.stderr)
        return 1

    return 0

if __name__ == "__main__":
    sys.exit(main())
