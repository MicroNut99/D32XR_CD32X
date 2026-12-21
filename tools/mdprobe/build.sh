#!/bin/bash
# edsd/build.sh - the SD card probe (run from the EverDrive menu, 32X attached, no CD)
#   bash edsd/build.sh               -> edsd/out/EDSD.32X (1 MB: the probe in bank 0, a pattern in bank 1)
#                                       + edsd/out/EDSDDATA.BIN (2 MB pattern: copy it beside the ROM)
#   NONCE=0x5A5A bash edsd/build.sh  a chosen nonce (default: from the clock); it shows top right on screen
#   ROOTDIR= / SEGA_TOOLCHAIN=       the toolchain (sh-elf and m68k-elf under it, ldscripts/), as edpack
# What it answers: MegaEverDrivePro_SDCARD.md section 4.4 - can a 32X program read the card, how fast, and what
# the SH2s may do meanwhile.  README.md says how to read the screen.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
if [ -n "${SEGA_TOOLCHAIN:-}" ]; then ROOTDIR="$SEGA_TOOLCHAIN"; fi
ROOTDIR="${ROOTDIR:-/opt/toolchains/sega}"
[ -x "$ROOTDIR/sh-elf/bin/sh-elf-gcc" ] || { echo "*** no toolchain at $ROOTDIR (set ROOTDIR= or SEGA_TOOLCHAIN=)"; exit 1; }
NONCE="${NONCE:-$(printf '0x%04X' $(( $(date +%s) & 0xFFFF )))}"
[ "$NONCE" != 0x0000 ] || NONCE=0x1234
make -C "$HERE" clean > /dev/null
make -C "$HERE" ROOTDIR="$ROOTDIR" PACK_NONCE="$NONCE"
mkdir -p "$HERE/out"
python3 "$HERE/tools/pad_markers.py" "$HERE/edsd.32x" "$NONCE" "$HERE/out/EDSD.32X" 1
python3 "$HERE/tools/make_data.py" "$HERE/out/EDSDDATA.BIN"
make -C "$HERE" clean > /dev/null
ls -l "$HERE/out/"
echo "==> copy EDSD.32X and EDSDDATA.BIN into one folder of the EverDrive's SD card (or EDSDDATA.BIN into /EDSD/);"
echo "    start EDSD.32X from the menu with the 32X attached, no disc; photograph the screen when it says DONE."
