#!/usr/bin/env python3
"""Pack A21s boot.img / dtb.img / dtbo.img in the stock Samsung format.

Layout replicated from the stock A21s boot.img (Android boot image
header v2, page size 2048):

    [boot header page 0x800][kernel Image raw, page-aligned]
    [ramdisk blob, page-aligned][dt_table (dtb.img), page-aligned]
    ["SEANDROIDENFORCE" trailer]

The ramdisk is kept verbatim from the stock image (tools/bootimg/
ramdisk.img, gzip-compressed cpio extracted from the stock boot.img),
and the 0x800-byte header template (tools/bootimg/header.bin) preserves
kernel/ramdisk addresses, cmdline, name, os_version and the id hash.
Only kernel_size is patched.

Usage:
    tools/pack_bootimg.py [--out out/a21s]
"""

import argparse
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOLS = os.path.join(ROOT, "tools", "bootimg")
PAGE = 0x800
TRAILER = b"SEANDROIDENFORCE"

DTBS_DIR = os.path.join(ROOT, "arch/arm64/boot/dts/exynos")
DTBOS_DIR = os.path.join(ROOT, "arch/arm64/boot/dts/samsung/a21s")
KERNEL_IMAGE = os.path.join(ROOT, "arch/arm64/boot/Image")

MKDTIMG = os.path.join(TOOLS, "mkdtimg")
HEADER_TEMPLATE = os.path.join(TOOLS, "header.bin")
RAMDISK = os.path.join(TOOLS, "ramdisk.img")
DTB_CFG = os.path.join(TOOLS, "dtb.cfg")
DTBO_CFG = os.path.join(TOOLS, "dtbo.cfg")


def pad_page(data: bytes) -> bytes:
    rem = len(data) % PAGE
    if rem:
        data += b"\0" * (PAGE - rem)
    return data


def run(cmd):
    print("+", " ".join(cmd))
    subprocess.run(cmd, check=True, cwd=ROOT)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=os.path.join(ROOT, "out", "a21s"))
    args = ap.parse_args()
    out = os.path.abspath(args.out)
    os.makedirs(out, exist_ok=True)

    for path in (MKDTIMG, HEADER_TEMPLATE, RAMDISK, DTB_CFG, DTBO_CFG, KERNEL_IMAGE):
        if not os.path.isfile(path):
            sys.exit(f"ERROR: missing {path}")

    # 1) dtb.img (base exynos3830.dtb) and dtbo.img (board overlays)
    dtb_img = os.path.join(out, "dtb.img")
    dtbo_img = os.path.join(out, "dtbo.img")
    run([MKDTIMG, "cfg_create", dtb_img, DTB_CFG, "-d", DTBS_DIR])
    run([MKDTIMG, "cfg_create", dtbo_img, DTBO_CFG, "-d", DTBOS_DIR])

    # 2) boot.img
    kernel = open(KERNEL_IMAGE, "rb").read()
    ramdisk = open(RAMDISK, "rb").read()
    dt_table = open(dtb_img, "rb").read()

    header = bytearray(open(HEADER_TEMPLATE, "rb").read())
    if len(header) != PAGE or header[:8] != b"ANDROID!":
        sys.exit("ERROR: bad header template")
    struct.pack_into("<I", header, 0x08, len(kernel))   # kernel_size
    struct.pack_into("<I", header, 0x10, len(ramdisk))  # ramdisk_size

    boot = (
        bytes(header)
        + pad_page(kernel)
        + pad_page(ramdisk)
        + pad_page(dt_table)
        + TRAILER
    )
    boot_path = os.path.join(out, "boot.img")
    with open(boot_path, "wb") as f:
        f.write(boot)

    print(f"boot.img: {boot_path} ({len(boot)} bytes, kernel {len(kernel)})")
    print(f"dtb.img:   {dtb_img} ({len(dt_table)} bytes)")
    print(f"dtbo.img:  {dtbo_img} ({os.path.getsize(dtbo_img)} bytes)")


if __name__ == "__main__":
    main()
