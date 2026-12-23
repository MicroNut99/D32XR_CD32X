#!/bin/bash
# D32XR CD32X - builds the disc: DOOM CD32X Fusion v3.0 booting from the Sega CD into the RAM
# cart (8 / 16 MB board: the game's second 2 MB in page 7), with D32XR's own Sega CD code (WADs,
# music, video, PCM sound effects) running in mega CD mode 2. README.md tells how.
#
#   ./build.sh 2>&1 | tee build_log.txt
#
# Needs (in the project folder's data/, never committed):
#   - your DOOM CD32X Fusion v3.0 ROM (any *.32x there, e.g. DCD32XF_V3.32x): its IWAD
#     is the game's data (tools/extract_iwad.py takes it out once -> data/doom32xf.wad)
#   - your DOOM CD32X Fusion disc image (DCD32XF_V3.bin or .iso): its files (WADs, music,
#     video) go on the new disc (tools/extract_iso.py copies them once -> data/fusion/)
#   - optional: splash.png (the picture of the loading screen: the DOOM logo)
#   - optional: plutonia.wad (+ hires/*.pk3), doom.wad + sigil/sigil.wad, sigil/sigil2.wad (+ pictures):
#     PLUTONIA.WAD, SIGIL.WAD, SIGIL_II.WAD (tools/make_game.py)
#   - optional: sigil_cdda/Track02..23.wav (SIGIL's music -> streamed PCM files, tools/make_sigil_cdda.sh)
#   - optional: sigil_albums/Track02..23.wav (MUSIC=sigil: the albums as CD audio, tools/make_sigil_albums.py)
#   - optional: music/Track02.wav ... (the CD audio tracks: DOOM / DOOM II / Resurrection / Plutonia's
#     soundtrack, Fusion's numbering); else the tracks of "DOOM CD32X FUSION V3 with IDKFA
#     Soundtrack/*.cue" in the project folder (IDKFA=<cue>); none: one silent track
# and the D32XR team's devkit (GENDEV, default /opt/d32xr-dk/opt/toolchains/sega) for the game,
# Chilly Willy's toolchain in /opt/toolchains/sega for the boot stack (cd32x/).
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
trap 'echo; echo "*** BUILD FAILED at line $LINENO: $BASH_COMMAND"' ERR
# CART=ED: the Mega EverDrive PRO as the 16 MB cart (CD32X BootCamp docs/12).  The game's second 2 MB
#   go to page 1 (the 4 MB cart's place) instead of page 7, which would hold the EverDrive's bank 31
#   (its battery RAM); the preload stays in pages 2-6.  The game's own 68000 program writes the
#   EverDrive's window registers for its page switches (src-md/crt0.s CD32X_ED) and turns the write
#   bit on for its saves.  ED-SAVE (always with CART=ED): the save (piece 11) and the CD loader's
#   preload record (piece 15) are in the EverDrive's save bank (bank 31, its battery RAM) instead of
#   page 1, which the EverDrive wipes at its menu - the game's 68000 program reads and writes the bank
#   itself (crt0.s), the launcher's Sub-CPU program routes CMD 61 there (CART_EDSAVE, listener M1SAVE=1)
#   and the launcher's header declares save RAM (EDCD_SAVE=1 -> make_edcd.py; kept on the SD card as
#   MEGA/gamedata/<the launcher>/bram.srm).  The saves persist; the WADs (10 MB of PSRAM, pages 2-6)
#   are still copied in at every boot - nothing can keep them.
#   CART=ED EDCD=1 bash build.sh   -> discs/D32XR_CD32X_R2_EDCD_DOOM/ + cd32x/subcpu/EDCD_DOOM.32X, the
#                                     launcher started from the EverDrive menu with the disc in the
#                                     Sega CD (BOOTCAMP=<folder>, default ../CD32X-BootCamp)
CART="${CART:-}"
case "$CART" in ""|ED) ;; *) echo "*** CART is ED or unset - stopping"; exit 1;; esac
PAGE=7; [ "$CART" = ED ] && PAGE=1
GAME_ED=""; [ "$CART" = ED ] && GAME_ED="CD32X_ED=1 CD32X_PAGE=1"
# EDCD=1: the ROM on the EverDrive disc is built for the cartridge boot's map (MODE1=1 -> CD32X_MODE1).
# Without it the game's own 68000 code reads the Mega CD where a CD boot puts it - Word RAM at 0x200000,
# which in cartridge mode is the cart - and the disc's file list comes back empty ("No playable WADs
# found on the CD", 26 Oct 2026, in ares and on the console).  That disc is then EverDrive-only.
[ "${EDCD:-0}" = 1 ] && GAME_ED="$GAME_ED CD32X_MODE1=1"
# ED-SAVE (above) and ED-PAGE: -DCART_ED is what compiles the four word writes to CTRL4-7 into the
# launcher's CMD 68 (the EverDrive ignores the single even byte the 16MB-PCB page register wants)
EDSAVE_M1=""; EDSAVE_DEFS=""; [ "$CART" = ED ] && { EDSAVE_M1="M1SAVE=1"; EDSAVE_DEFS=" -DCART_EDSAVE -DCART_ED"; export EDCD_SAVE=1; }
# the music (README "Music"): MUSIC=idkfa (default) - CD audio = Fusion's IDKFA soundtrack, SIGIL's
# songs streamed from the data track; MUSIC=sigil - CD audio = SIGIL's and SIGIL II's songs
MUSIC="${MUSIC:-idkfa}"
CDONLY=""; [ "$MUSIC" = sigil ] && CDONLY=1
# the title fire (README: "The title fire"): on unless FIRE=0
FIRE="${FIRE-1}"; [ "$FIRE" = 0 ] && FIRE=""; export FIRE
# ROMMAPS="E5M9 E6M8 ..." (the SIGIL edition, README "SIGIL in the ROM"): those SIGIL / SIGIL II maps,
# too big for the 32X's RAM from the CD, go into the game's ROM image (their read-only parts used in
# place: tools/make_rommaps.py, d32xr/p_setup.c). The room comes from DOOM II's monster sprites, so
# the games that need them (DOOM II, TNT MINI, PLUTONIA, RESURRECTION) and MAPDEV are left off.
ROMMAPS="${ROMMAPS:-}"

# the names (MicroNut99, 26 Oct 2026: every new .32X and bin/cue carries a unique EDCD tag, so nothing
# can overwrite the 16 MB-cart build's or another variant's): the EverDrive build's disc is
# D32XR_CD32X_R2_EDCD_DOOM[_SIGIL][_ROMMAPS] and its launcher EDCD_DOOM[_SIGIL][_ROMMAPS].32X - the
# EverDrive keeps each launcher's saves under its own name (MEGA/gamedata/<launcher>/bram.srm), so a
# variant never reads another's.  The 16 MB-cart disc keeps its own name, as burned.
ED_TAG=""
if [ "$CART" = ED ]; then
  ED_TAG="_EDCD_DOOM"
  [ "$MUSIC" = sigil ] && ED_TAG="${ED_TAG}_SIGIL"
  [ -n "${ROMMAPS:-}" ] && ED_TAG="${ED_TAG}_ROMMAPS"
  [ "${NOPRELOAD:-0}" = 1 ] && ED_TAG="${ED_TAG}_NP"
  # EDCD_VER=<n>: a version on the disc's and the launcher's names (..._V<n>), so a new build never
  # overwrites the one before it (the launcher's saves follow its name)
  [ -n "${EDCD_VER:-}" ] && ED_TAG="${ED_TAG}_V${EDCD_VER}"
fi
# NOPRELOAD=1 without CART=ED: the disc gets _NP too, so it never overwrites the preload build's
[ "$CART" != ED ] && [ "${NOPRELOAD:-0}" = 1 ] && ED_TAG="_NP"
# CART4=1: the disc gets _4MB, so it never overwrites the 8 / 16 MB disc (D32XR_CD32X_R2) - the README's
# commands said NAME=..._4MB, which build.sh ignores (DISC_NAME, below), so that build wrote over the R2 disc
[ -n "${CART4:-}" ] && ED_TAG="${ED_TAG}_4MB"
# BRAMSAVE=1 (off by default; the owner, 28 Oct 2026, for the 4 MB disc): the save is the file D32XR_DOOM_
# in the Sega CD's own backup RAM (2048 bytes, 32 blocks) instead of piece 11 of the RAM cart's save area;
# the first boot moves a cart save over (tools/build_game.sh, src-md/crt0.s read_sram).  The disc gets _BRAM.
# Not with CART=ED: the EverDrive build keeps its save in the EverDrive's save bank (ED-SAVE).
if [ -n "${BRAMSAVE:-}" ]; then
  [ "$CART" = ED ] && { echo "*** BRAMSAVE=1 is for the RAM cart discs, not CART=ED (its save is in the EverDrive's save bank) - stopping"; exit 1; }
  export BRAMSAVE
  ED_TAG="${ED_TAG}_BRAM"
fi
# PAIN=1 (off by default; the owner, 28 Oct 2026): the Pain Elemental - D32XR's code for it (viciious/d32xr,
# 23-25 Oct 2026: the monster, the Icon of Sin spawning it, the cast) and its data made from your
# data/doom2.wad (tools/make_pain.py): its sprites in the IWAD, its three sounds in SOUNDS.WAD, the 64
# Pain Elementals back in DOOM II's maps (Fusion has Cacodemons there) and kept in PLUTONIA.WAD. The 118 KB
# of sprites need room in the game's 4 MB: more walls go to 16 colours (tools/make_cart4.py --any-size,
# the least colour lost first) and, on the 4 MB RAM cart, some of its frames are drawn at half width.
# The disc gets _PAIN. Not with ROMMAPS (the SIGIL disc).
if [ -n "${PAIN:-}" ]; then
  [ -n "$ROMMAPS" ] && { echo "*** PAIN=1 is for the DOOM disc, not ROMMAPS - stopping"; exit 1; }
  export PAIN
  ED_TAG="${ED_TAG}_PAIN"
fi
# CARTCD=1 (off by default; the owner, 28 Oct 2026): the 32X+CD version, the way Fusion itself runs - the game
# as a cartridge ROM for a flash cart (discs/<name>/<name>.32x: the Mega EverDrive X3 / X5 / X7 / PRO's SD card)
# and a disc the Sega CD reads for it in mode 1 (the WADs, the sounds, the video, the CD audio). The ROM is
# D32XR's own cartridge build (no CD32X=1: no boot stack, no RAM cart pages, no loading, saves in the
# cartridge's save RAM as Fusion's), as the SIGIL 32X+CD project builds SIGIL; the disc a plain data track.
# The names get _32XCD. Not with CART, EDCD, CART4, BRAMSAVE or ROMMAPS (those are the boot-stack versions).
# CARTSD=1 (off by default; the owner, 21 Dec 2026: "Go" - DOOM with no Sega CD, everything from the SD card): the
# CARTCD=1 cartridge for the Mega EverDrive PRO (its SSF mode and save bank, CARTCD_ED), with no Sega CD at all - the
# WADs read from the EverDrive's SD card (src-md/sd_fs.c: krikzz's MCU protocol, MicroNut99/SDCard-DeepStorage), the
# music from MD+ (the .cue beside the .32x: D32XR's own megasd.c), the sound effects from the 32X's PWM (the IWAD's).
# Makes discs/<name>/: <name>.32x + <name>.cue + <name>.bin (MD+: the EverDrive's OS turns it on for a .32x with a
# .cue of its name) and DOOM32X_SDFX/ (the WADs + DIR.BIN, tools/make_sd_dir.py) for the SD card's root. The names get
# _SD. Left out (README "CARTSD"): the FMV intro, SOUNDS.WAD (the Sega CD's own effects), FM music of a disc WAD.
# CARTX=1 (off by default; the owner, 22 Dec 2026: DOOM on the Mega EverDrive X7 / X5 the way V11 is on the PRO - one .32x
# and the DOOM32X_SDFX folder on the SD card - with a Sega CD for the sound, no disc needed): the CARTSD=1 build with the card
# read by the game itself (the X series has no MCU for games: src-md/x7_sd.h, SDCard-DeepStorage xseries/x7sd), no FPGA
# core: the effects from the Sega CD's PCM chip and the FM music through its Word RAM, as Fusion has them (CD audio with a
# disc in the drive); the save in DOOM32X.SAV on the card; the X series' CTRL0 bits (EDX=1).  Same folder as the PRO's.
if [ -n "${CARTX:-}" ]; then
  export CARTSD=1 CARTX EDX=1
fi
if [ -n "${CARTSD:-}" ]; then
  export CARTCD=1 CARTCD_ED=1 CARTSD
  ED_TAG="${ED_TAG}_SD"
fi
if [ -n "${CARTCD:-}" ]; then
  { [ -n "$CART" ] || [ "${EDCD:-0}" = 1 ] || [ -n "${CART4:-}" ] || [ -n "$ROMMAPS" ]; } \
    && { echo "*** CARTCD=1 is a version of its own: not with CART, EDCD, CART4 or ROMMAPS - stopping"; exit 1; }
# BRAMSAVE with CARTCD: only the X-series cart (EDX=1, 22 Dec 2026: the X7 loses its cart save at a power-off)
[ -n "${BRAMSAVE:-}" ] && [ -z "${EDX:-}" ] && { echo "*** CARTCD=1 BRAMSAVE=1 is for EDX=1 only - stopping"; exit 1; }
  ED_TAG="_32XCD${ED_TAG}"
fi
# ADDED_WADS=1 (off by default; the owner, 23 Dec 2026: "remove all of the added wads. Make sure only the orginal WADs are
# on the menu"): the games converted from PC WADs (PLUTONIA, TNT Evilution, the megawads, SIGIL). Their maps have walls,
# floors and skies replaced by Fusion's where their own do not fit, so no release has them. Without it every version has
# Fusion's own games only - DOOM, DOOM II, RESURRECTION, TNT MINI - byte for byte (checked below), and no PLUTEX.
ADDED_WADS="${ADDED_WADS:-}"; [ "$ADDED_WADS" = 0 ] && ADDED_WADS=""
[ -n "${PLUTEX:-}" ] && [ -z "$ADDED_WADS" ] && { echo "*** PLUTEX=1 is Plutonia's: it needs ADDED_WADS=1 (not for a release) - stopping"; exit 1; }
[ "$MUSIC" = sigil ] && [ -z "$ADDED_WADS" ] && { echo "*** the SIGIL disc is converted WADs only: it needs ADDED_WADS=1 (not for a release) - stopping"; exit 1; }
# PLUTEX=1 (off by default; the owner, 28 Oct 2026: "Fix Plutonia's missing elements"): Plutonia's own walls,
# floors and skies in place of the look-alikes. The cart's memory is RAM (the RAM cart, the EverDrive's PSRAM),
# so the game writes its own image while it runs: the base game's textures and flats Plutonia never uses itself
# are moved together into one block at the IWAD's end (tools/make_cartblk.py, about 270 KB), and each Plutonia
# map's pictures that do not fit its RAM are written into that block from the disc when the map loads (the
# 68000, src-md/crt0.s cart_write; d32xr/p_setup.c) and drawn from there. Any other game puts the block back
# first (PLUTONIA.WAD carries its bytes: CARTPOOL) - also after a reset, as the cart keeps its memory.
# With CARTCD=1: the cartridge is for the Mega EverDrive PRO in its SSF mode (its write bit; the save in its save
# bank, as the EDCD discs) - CARTCD_ED. The names get _PLUTEX. Not with ROMMAPS (no Plutonia on that disc).
if [ -n "${PLUTEX:-}" ]; then
  [ -n "$ROMMAPS" ] && { echo "*** PLUTEX=1 is for the DOOM disc (Plutonia), not ROMMAPS - stopping"; exit 1; }
  [ -f "$HERE/data/plutonia.wad" ] || { echo "*** PLUTEX=1 needs data/plutonia.wad - stopping"; exit 1; }
  export PLUTEX
  ED_TAG="${ED_TAG}_PLUTEX"
  [ -n "${CARTCD:-}" ] && export CARTCD_ED=1
fi
# EDX=1 (with CARTCD=1 PLUTEX=1; off by default): that cartridge for the Mega EverDrive X3 / X5 / X7 instead of
# the PRO (krikzz's extended SSF notes for them, 22.09.2014: the same write bit; their battery SRAM is the upper
# 256 KB of bank 31, the rest of banks 30-31 their OS's - the reverse of the PRO, so the PRO cartridge must not
# run on them; CTRL0's X bit, 32X mode, set in every write) - CARTCD_EDX. The names get _X.
if [ -n "${EDX:-}" ]; then
  [ -z "${CARTCD:-}" ] && { echo "*** EDX=1 is for CARTCD=1 (or CARTX=1) - stopping"; exit 1; }
  export CARTCD_ED=1
  export CARTCD_EDX=1
  ED_TAG="${ED_TAG}_X"
fi
# The override is DISC_NAME, NOT NAME: WSL exports NAME (the Windows machine's name) into every shell,
# so ${NAME:-...} silently takes it - the 26 Oct 13:18 build wrote discs/Mumra/Mumra.cue on a host
# called Mumra, with no EDCD tag on it at all.
NAME="${DISC_NAME:-D32XR_CD32X_R2$ED_TAG}"
if [ "$CART" = ED ]; then
  EDCD_32X="EDCD_DOOM${ED_TAG#_EDCD_DOOM}.32X"    # EDCD_DOOM.32X, EDCD_DOOM_SIGIL.32X, ...
else
  # EDCD=1 without CART=ED: the launcher carries the page-7 program (the 16MB-PCB cart), which is
  # NOT the EverDrive's - its own name, so it can never overwrite the EverDrive build's saves
  EDCD_32X="EDCD_DOOM_PAGE7${ROMMAPS:+_ROMMAPS}.32X"
fi
DATA="$HERE/data"
ROMS="$HERE/cd32x/subcpu/ROMS"
mkdir -p "$ROMS" "$HERE/build"

echo "==> game data"
if [ ! -f "$DATA/doom32xf.wad" ]; then
  ROM="$(ls "$DATA"/*.32x "$DATA"/*.32X 2>/dev/null | head -1)"
  [ -n "$ROM" ] || { echo "*** put your Doom 32X Resurrection v3.5 ROM (.32x) in $DATA - stopping"; exit 1; }
  python3 "$HERE/tools/extract_iwad.py" "$ROM" "$DATA/doom32xf.wad"
fi
if [ ! -f "$DATA/fusion/SOUNDS.WAD" ]; then
  IMG="$(ls "$DATA"/*.bin "$DATA"/*.BIN "$DATA"/*.iso "$DATA"/*.ISO 2>/dev/null | head -1)"
  [ -n "$IMG" ] || { echo "*** put your DOOM CD32X Fusion disc image (.bin or .iso) in $DATA - stopping"; exit 1; }
  python3 "$HERE/tools/extract_iso.py" "$IMG" "$DATA/fusion"
fi
# the disc's files: the Fusion disc's, plus PLUTONIA.WAD made from your plutonia.wad (a fifth game
# in the select menu, tools/make_game.py; README "Plutonia")
DISC="$HERE/build/disc_files"; rm -rf "$DISC"; mkdir -p "$DISC"; cp -r "$DATA/fusion/." "$DISC/"
# left off the IDKFA disc to make room (README "The disc"): Fusion's map-testing MAPDEV.WAD (the
# menu hides it) and the loose VGM folders (copies of music already inside the WADs; never read).
# CUT="" keeps them all.
if [ "$MUSIC" = sigil ]; then CUT="${CUT-}"           # the SIGIL disc has room for everything
else CUT="${CUT-MAPDEV.WAD VGM_DOOM VGM_DOOM_II VGM_PLUTONIA VGM_TNT}"; fi
[ -n "$ROMMAPS" ] && CUT="$CUT MAPDEV.WAD DOOM_II.WAD TNT_MINI.WAD RESURRECTION.WAD VGM_DOOM_II VGM_PLUTONIA VGM_TNT"
# SIGILONLY=1 (with ROMMAPS): DOOM.WAD left off too - only SIGIL and SIGIL II on the disc, so the
# textures and flats only DOOM's maps use make room for one more ROM map
[ -n "$ROMMAPS" ] && [ -n "${SIGILONLY:-}" ] && CUT="$CUT DOOM.WAD VGM_DOOM"
for f in $CUT; do rm -rf "$DISC/$f"; done
# PLUT_INTERPIC=<picture file>, or a data/plutonia_interpic.png / .jpg: your own picture for Plutonia's
# intermission screen in place of the WAD's INTERPIC (tools/make_game.py --interpic; a 320 x 200 picture
# fills the screen as the WAD's does). Neither: the WAD's own, as before
PIP="${PLUT_INTERPIC:-}"
if [ -z "$PIP" ]; then for f in "$DATA/plutonia_interpic.png" "$DATA/plutonia_interpic.jpg"; do [ -f "$f" ] && { PIP="$f"; break; }; done; fi
[ -n "$PIP" ] && [ ! -f "$PIP" ] && { echo "*** PLUT_INTERPIC: $PIP not found - stopping"; exit 1; }
if [ -n "$ADDED_WADS" ] && [ -f "$DATA/plutonia.wad" ] && [ -z "$ROMMAPS" ]; then
  echo "==> PLUTONIA.WAD (from data/plutonia.wad${HIRES:+}, budgets ${PLUT_BUDGETS:-tools/plutonia_budgets.txt})"
  [ -n "$PIP" ] && echo "    intermission picture: $PIP"
  PK="$(ls "$DATA"/hires/*.pk3 2>/dev/null | head -1)"; [ "${HIRES:-1}" = 0 ] && PK=""
  python3 "$HERE/tools/make_game.py" --game plutonia --pc "$DATA/plutonia.wad" --base "$DATA/doom32xf.wad" --fusion "$DATA/fusion" \
          ${PK:+--hires "$PK"} ${PAIN:+--keep-pain} --budgets "${PLUT_BUDGETS:-$HERE/tools/plutonia_budgets.txt}" \
          ${PLUTEX:+--cart-keep-out "$HERE/build/plutex_keep.txt"} ${PIP:+--interpic "$PIP"} \
          --out "$DISC/PLUTONIA.WAD" --report "$HERE/build/plutonia_report.txt" > "$HERE/build/plutonia_log.txt" \
    || { tail -20 "$HERE/build/plutonia_log.txt"; echo "*** PLUTONIA.WAD failed"; exit 1; }
  tail -1 "$HERE/build/plutonia_log.txt"
fi
# TNT: Evilution, all 32 maps (22 Dec 2026, the owner: "Lets add TNT Evo Full"): TNT_EVILUTION.WAD from your
# data/tnt.wad (Final Doom), converted as PLUTONIA.WAD is (tools/make_game.py --game tnt); the RAM per map estimated
# from the map's size (no measured budgets yet); it takes the place of Fusion's TNT MINI. Not in PLUTEX's cart
# block: with TNT's base textures kept too the block shrank from 264 to 190 KB and Plutonia lost MAP28 / MAP29
# (tried 22 Dec 2026), so MAP20, MAP21, MAP27 and MAP31 (190-208 KB of level data) stay out; the block is put
# back from PLUTONIA.WAD before a TNT map, as for DOOM's
if [ -n "$ADDED_WADS" ] && [ -f "$DATA/tnt.wad" ] && [ -z "$ROMMAPS" ]; then
  echo "==> TNT_EVILUTION.WAD (from data/tnt.wad)"
  PK="$(ls "$DATA"/hires/*.pk3 2>/dev/null | head -1)"; [ "${HIRES:-1}" = 0 ] && PK=""
  python3 "$HERE/tools/make_game.py" --game tnt --pc "$DATA/tnt.wad" --base "$DATA/doom32xf.wad" --fusion "$DATA/fusion" \
          ${PK:+--hires "$PK"} ${PAIN:+--keep-pain} ${TNT_BUDGETS:+--budgets "$TNT_BUDGETS"} \
          --out "$DISC/TNT_EVILUTION.WAD" --report "$HERE/build/tnt_report.txt" > "$HERE/build/tnt_log.txt" \
    || { tail -20 "$HERE/build/tnt_log.txt"; echo "*** TNT_EVILUTION.WAD failed"; exit 1; }
  tail -1 "$HERE/build/tnt_log.txt"
  # the full game in place of Fusion's 14-map TNT MINI (the owner: "TNT Mini can be removed of course")
  rm -f "$DISC/TNT_MINI.WAD"
fi
# Doom II megawads (22 Dec 2026, the owner: "No Rest for the Living, Doom 2 the Way id Did, Memento Mori 1 & 2,
# Plutonia 2"): each a game of its own on the menu, from data/megawads/<folder>/ (the WAD as downloaded, unzipped) on
# your data/doom2.wad (tools/make_game.py --game megawad); its maps that fit the 32X's RAM, DOOM II's music.
# Lines: the menu's file name | its folder | its WAD | its title | the names' file (or -) | its own exits (or -)
MEGAWADS="${MEGAWADS-DOOM2_TWID.WAD|d2twid|D2TWID.wad|Doom 2 the Way id Did|D2TWID.deh|-
SCYTHE.WAD|scythe|SCYTHE.WAD|Scythe|scythe.txt|-
REVOLUTION.WAD|tvr|TVR!.WAD|Revolution!|-|-
DEMONFEAR.WAD|dmonfear|Dmonfear.wad|Demonfear|Dfearlvl.txt|-}"
# measured and left off by the owner (22 Dec 2026): Plutonia 2 (9 of its 32 maps fit), No Rest for the Living (2 of 9),
# Memento Mori (24 of 32), Memento Mori II (15 of 32), Doom 64 for Doom II (15 of 32, the WAD's own monster changes),
# Scythe X (3 of 10);
# MEGAWADS="...
# DOOM_64.WAD|D64D2|D64D2.wad|Doom 64 for Doom II|d64d2.deh|-
# MEMENTO_MORI.WAD|mm_allup|MM.WAD|Memento Mori|AUTHORS.TXT|-
# MEMENTO_MORI_2.WAD|mm2|MM2.WAD|Memento Mori II|MM2.TXT|-
# PLUTONIA_2.WAD|pl2|PL2.WAD|Plutonia 2|PL2.DEH|-
# NO_REST.WAD|nerve|NERVE.WAD|No Rest for the Living|-|MAP04=MAP09,MAP09>MAP05" puts them back
if [ -n "$ADDED_WADS" ] && [ -f "$DATA/doom2.wad" ] && [ -z "$ROMMAPS" ]; then
  while IFS='|' read -r OUTW DIR W TITLE NF SEC; do
    [ -n "$OUTW" ] || continue
    [ -f "$DATA/megawads/$DIR/$W" ] || { echo "    (no data/megawads/$DIR/$W: $OUTW left out)"; continue; }
    echo "==> $OUTW (from data/megawads/$DIR/$W)"
    G="${OUTW%.WAD}"
    NFO=""; [ "$NF" != - ] && NFO="--names-from $DATA/megawads/$DIR/$NF"
    SECO=""; [ "$SEC" != - ] && SECO="--secret $SEC"
    python3 "$HERE/tools/make_game.py" --game megawad --name "$TITLE" --pc "$DATA/doom2.wad" "$DATA/megawads/$DIR/$W" \
            --base "$DATA/doom32xf.wad" --fusion "$DATA/fusion" ${PAIN:+--keep-pain} $NFO $SECO \
            --out "$DISC/$OUTW" --report "$HERE/build/${G}_report.txt" > "$HERE/build/${G}_log.txt" \
      || { tail -20 "$HERE/build/${G}_log.txt"; echo "*** $OUTW failed"; exit 1; }
    echo "    $(grep -c 'TOO BIG' "$HERE/build/${G}_report.txt") maps too big for the 32X, left out: $(grep 'TOO BIG' "$HERE/build/${G}_report.txt" | awk '{printf "%s ", $1}')"
  done <<< "$MEGAWADS"
fi
# SIGIL / SIGIL II (README "SIGIL"): episodes 5 / 6 on top of your doom.wad, music = the disc's CD audio
rm -f "$HERE"/build/rom_sigil*.wad
# the first of these files that exists, in the order given (ls would sort them)
first_of() { for f in "$@"; do [ -f "$f" ] && { echo "$f"; return; }; done; }
for G in sigil sigil2; do
  # SIGIL and SIGIL II are on their own disc (MUSIC=sigil, with their own CD audio); the DOOM
  # disc leaves them off (WITHSIGIL=1 puts them back, with the streamed SPCM music)
  [ -n "$ADDED_WADS" ] || continue
  [ "$MUSIC" = sigil ] || [ -n "${WITHSIGIL:-}" ] || continue
  if [ $G = sigil ]; then PW=sigil.wad; PIC=sigil; OUTW=SIGIL.WAD; CDT=1
  else                    PW=sigil2.wad; PIC=Sigil2; OUTW=SIGIL_II.WAD; CDT=12; fi
  SMUS="--music spcm"; [ "$MUSIC" = sigil ] && SMUS="--music cd --cdtrack $CDT"
  [ -f "$DATA/sigil/$PW" ] && [ -f "$DATA/doom.wad" ] || continue
  # the pictures: the title <name>.jpg, else <name>_1.jpg, .png, the .webp from the SIGIL download
  # (the first that exists); the tally / loading background of both: art/sigil-wallpaper.jpg (in
  # the repository); SIGILPIC=<file> another picture for both (lump:SIGILINT / lump:SIGILIN2: a WAD's
  # own art). SIGIL II's lion-head switch (SW1LION / SW2LION: E6M8's start pillar) shows the goat
  # from that picture (its middle strip); SIGILPILLAR=0 keeps the lion
  PIC="$(first_of "$DATA/sigil/$PIC.jpg" "$DATA/sigil/${PIC}_1.jpg" "$DATA/sigil/$PIC.png" "$DATA/sigil/$PIC.webp")"
  WALL="$HERE/art/sigil-wallpaper.jpg"
  TEXIMG=""; [ $G = sigil2 ] && [ "${SIGILPILLAR:-1}" != 0 ] \
    && TEXIMG="--tex-image SW1LION,SW2LION=$HERE/art/sigil-wallpaper.jpg@0.288,0.05,0.71,0.888"
  [ -n "${SIGILPIC:-}" ] && WALL="$SIGILPIC"
  echo "==> $OUTW (from data/sigil/$PW${ROMMAPS:+; ROM maps of $ROMMAPS})"
  ROMOPT=""; [ -n "$ROMMAPS" ] && ROMOPT="--rom-maps $HERE/build/rom_$G.wad --rom ${ROMMAPS// /,} --rom-budget ${ROMBUDGET:-64}${ROMBUDGETS:+ --rom-budgets ${ROMBUDGETS// /,}}"
  python3 "$HERE/tools/make_game.py" --game $G --pc "$DATA/doom.wad" "$DATA/sigil/$PW" --base "$DATA/doom32xf.wad" \
          --fusion "$DATA/fusion" --title "$PIC" --interpic "$WALL" $TEXIMG $SMUS $ROMOPT \
          --out "$DISC/$OUTW" --report "$HERE/build/${G}_report.txt" > "$HERE/build/${G}_log.txt" \
    || { tail -20 "$HERE/build/${G}_log.txt"; echo "*** $OUTW failed"; exit 1; }
  tail -1 "$HERE/build/${G}_log.txt"
done
# SIGIL's and SIGIL II's music: streamed PCM files on the data track (folders SIGIL/ and SIGIL2/,
# tools/make_spcm.py) from data/sigil_cdda/Track02-23.wav (tools/make_sigil_cdda.sh)
if [ "$MUSIC" != sigil ] && { [ -f "$DISC/SIGIL.WAD" ] || [ -f "$DISC/SIGIL_II.WAD" ]; }; then
  if [ -f "$DATA/sigil_cdda/Track23.wav" ]; then
    echo "==> SIGIL music (streamed PCM files, from data/sigil_cdda)"
    python3 "$HERE/tools/make_spcm.py" "$DATA/sigil_cdda" "$DISC" > "$HERE/build/spcm_log.txt" \
      || { tail -5 "$HERE/build/spcm_log.txt"; echo "*** SIGIL music failed"; exit 1; }
    tail -1 "$HERE/build/spcm_log.txt"
  else
    echo "    no data/sigil_cdda/Track02-23.wav: SIGIL plays no music (tools/make_sigil_cdda.sh makes them)"
  fi
fi
# without ADDED_WADS: Fusion's own WADs and nothing else, unchanged
if [ -z "$ADDED_WADS" ]; then
  for f in "$DISC"/*.WAD; do
    b="$(basename "$f")"
    case "$b" in DOOM.WAD|DOOM_II.WAD|RESURRECTION.WAD|TNT_MINI.WAD|SOUNDS.WAD|MAPDEV.WAD) ;; *) echo "*** $b is not one of Fusion's own WADs - stopping"; exit 1;; esac
    cmp -s "$f" "$DATA/fusion/$b" || { echo "*** $b is not Fusion's file - stopping"; exit 1; }
  done
  echo "    the games: $(cd "$DISC" && ls *.WAD | grep -v SOUNDS | tr '\n' ' ')- Fusion's own files, unchanged"
fi
IWAD="$DATA/doom32xf.wad"
# PAIN=1: the Pain Elemental's sprites into the IWAD, its sounds and its places on the disc (tools/make_pain.py)
if [ -n "${PAIN:-}" ]; then
  echo "==> the Pain Elemental on the disc (tools/make_pain.py, from data/doom2.wad)"
  python3 "$HERE/tools/make_pain.py" disc --doom2 "$DATA/doom2.wad" --disc "$DISC"
fi
if [ -n "$ROMMAPS" ]; then
  echo "==> the ROM maps ($ROMMAPS) into the game's IWAD"
  # NOREJECT=1: the ROM maps without reject tables (more room, more sight checks)
  python3 "$HERE/tools/make_rommaps.py" --iwad "$DATA/doom32xf.wad" --maps $(ls "$HERE"/build/rom_sigil*.wad) \
          --disc $(ls "$DISC"/*.WAD) ${NOREJECT:+--no-reject} --out "$HERE/build/rom_iwad.wad"
  IWAD="$HERE/build/rom_iwad.wad"
fi
# CART4=1: the DOOM disc for the 4 MB RAM cart too (README "Building", 1b): textures and flats no game
# uses stubbed, 13 walls in 4-bit (16 colours), so the game ends below the cart's save area
if [ -n "${CART4:-}" ] && [ -z "$ROMMAPS" ] && [ -z "${PAIN:-}" ]; then
  echo "==> the IWAD for the 4 MB cart (tools/make_cart4.py)"
  python3 "$HERE/tools/make_cart4.py" --iwad "$DATA/doom32xf.wad" --disc $(ls "$DISC"/*.WAD) \
          --out "$HERE/build/cart4_iwad.wad" > "$HERE/build/cart4_log.txt" \
    || { tail -5 "$HERE/build/cart4_log.txt"; echo "*** 4 MB IWAD failed"; exit 1; }
  cat "$HERE/build/cart4_log.txt"
  IWAD="$HERE/build/cart4_iwad.wad"
fi
# PAIN=1: the IWAD with the Pain Elemental fits the game's 4 MB (CART=ED, the 8 / 16 MB carts) or ends below
# the 4 MB cart's save area (CART4=1), with a 222 KB program (D32XR's code + the Pain Elemental's)
if [ -n "${PAIN:-}" ]; then
  PROGKB=222; [ -n "${CARTSD:-}" ] && PROGKB=228   # CARTSD: the SD card's code (src-md/sd_fs.c) and the FPGA sound core's (marssound.c), and the core's 1 KB window at the 4 MB's end
  LIMIT=$((0x400000 - PROGKB * 1024)); [ -n "${CART4:-}" ] && LIMIT=$((0x3F0000 - PROGKB * 1024))
  echo "==> the IWAD with the Pain Elemental's sprites, for the game's 4 MB (tools/make_pain.py, limit $LIMIT)"
  python3 "$HERE/tools/make_pain.py" iwad --iwad "$IWAD" --doom2 "$DATA/doom2.wad" --disc $(ls "$DISC"/*.WAD) \
          --limit $LIMIT --out "$HERE/build/cart4_iwad.wad" > "$HERE/build/cart4_log.txt" \
    || { tail -5 "$HERE/build/cart4_log.txt"; echo "*** the IWAD with the Pain Elemental does not fit"; exit 1; }
  cat "$HERE/build/cart4_log.txt"
  IWAD="$HERE/build/cart4_iwad.wad"
fi
# PLUTEX=1 (above): the cart block in the game's IWAD, then PLUTONIA.WAD again with its pictures for the block
# (the first PLUTONIA.WAD told which base textures and flats Plutonia uses itself: build/plutex_keep.txt)
if [ -n "${PLUTEX:-}" ]; then
  PLIMIT=$((0x400000 - ${PROGKB:-222} * 1024)); [ -n "${CART4:-}" ] && PLIMIT=$((0x3F0000 - ${PROGKB:-222} * 1024))
  echo "==> PLUTEX: the cart block in the IWAD (tools/make_cartblk.py, limit $PLIMIT)"
  python3 "$HERE/tools/make_cartblk.py" --iwad "$IWAD" --keep "$HERE/build/plutex_keep.txt" \
          --out "$HERE/build/plutex_iwad.wad" --limit $PLIMIT || { echo "*** the cart block failed"; exit 1; }
  IWAD="$HERE/build/plutex_iwad.wad"
  echo "==> PLUTONIA.WAD with its pictures for the cart block (tools/make_game.py --cart-iwad)"
  python3 "$HERE/tools/make_game.py" --game plutonia --pc "$DATA/plutonia.wad" --base "$DATA/doom32xf.wad" --fusion "$DATA/fusion" \
          ${PK:+--hires "$PK"} ${PAIN:+--keep-pain} --budgets "${PLUT_BUDGETS:-$HERE/tools/plutonia_budgets.txt}" \
          --cart-iwad "$IWAD" ${PIP:+--interpic "$PIP"} --out "$DISC/PLUTONIA.WAD" --report "$HERE/build/plutonia_report.txt" > "$HERE/build/plutonia_log.txt" \
    || { tail -20 "$HERE/build/plutonia_log.txt"; echo "*** PLUTONIA.WAD (PLUTEX) failed"; exit 1; }
  tail -1 "$HERE/build/plutonia_log.txt"
  echo "    $(grep -oE '[0-9]+ substituted' "$HERE/build/plutonia_report.txt" | awk '{s+=$1} END {print s+0}') look-alikes left in all of Plutonia (build/plutonia_report.txt)"
fi
if [ -z "${CARTCD:-}" ]; then
echo "==> preload (the WADs kept in the 16 MB cart, pages 2-6)"
# NOPRELOAD=1 (off by default): nothing preloaded - the loader copies the game's 4 MB only and the game
# reads every WAD from the CD, D32XR's own mode-1 way (its native cart + Mega CD path).  For the EverDrive
# (CART=ED): its menu wipes the PSRAM, so the preload was copied again on every start - about 10 MB, some
# 3 1/2 minutes more of loading each time - and the game's preload reads (68000 with RV = 1, its own
# CTRL4-7 page switches, straight into the frame buffer) are the part of the boot no console has run yet.
# The disc and launcher get _NP in their names (above).  tools/make_preload.py reads NOPRELOAD itself.
export NOPRELOAD="${NOPRELOAD:-0}"
python3 "$HERE/tools/make_preload.py" plan "$DISC" "$HERE/build/preload.json" \
        "$HERE/build/cd32x_preload.h" "$HERE/cd32x/subcpu/preload_names.h"
echo "==> game (DOOM CD32X Fusion v3.0, CD32X=1${FIRE:+, with the title fire})"
DRAWDIST="${DRAWDIST:-}" ROMMAPS="$ROMMAPS" IWAD="$IWAD" CDONLY="$CDONLY" PRELOAD_H="$HERE/build/cd32x_preload.h" bash "$HERE/tools/build_game.sh" "$HERE/build/D32XR_CD32X.32x" CD32X=1 $GAME_ED
PREP_MODE1=""; if [ "${EDCD:-0}" = 1 ]; then PREP_MODE1="--mode1"; fi   # MODE1-1 (EDCD=1, below): the RAM jump table too
python3 "$HERE/tools/prep_openlara_cd.py" $PREP_MODE1 "$HERE/build/D32XR_CD32X.32x" "$ROMS/D32XR.32X"
# the ROM map disc (SIGIL): cut to its used length, so it also runs on the 4 MB RAM cart beside
# the save area when it fits (tools/fit_4mb.py)
{ [ -n "$ROMMAPS" ] || [ -n "${CART4:-}" ]; } && python3 "$HERE/tools/fit_4mb.py" "$ROMS/D32XR.32X" "$IWAD"
python3 "$HERE/tools/make_preload.py" loader "$HERE/build/preload.json" "$ROMS/D32XR.32X" "$HERE/cd32x/sh2/preload.h"
echo "==> loading screen"
# --ed: "LOADING GAME" instead of "FIRST TIME: COPYING ..." - the EverDrive's PSRAM has no battery and
# its menu wipes banks 0-29, so every boot is the first one (MicroNut99, 26 Oct 2026)
# LOADER_DIAG=1: the loading screen OFF, so the Sub-CPU's green status text shows through - STATE:4Cnn
# is the ROM chunk being copied, 4C00-4C7F, then the preload's.  For a load that stops: the number says
# where, and whether it is still moving behind a picture that has stopped being redrawn.  The 32X layer
# is what the splash draws on, and the loader's own waits for it are the only unbounded ones in the copy.
CDL_SPLASH=1; [ "${LOADER_DIAG:-0}" = 1 ] && CDL_SPLASH=0
# LOADER_CHECK=1 (off by default): a loader stop shows its STATE:4DEx code over the loading screen instead
# of a bar that just stops, and the ROM is checked again right before the game starts (4DE6 = it changed
# after its first check).  Nothing else changes; without it the loader is built as before.
CDL_CHECK=""; [ "${LOADER_CHECK:-0}" = 1 ] && CDL_CHECK=" -DCDL_LOADER_CHECK=1"
SPLASH_ED=""; [ "$CART" = ED ] && SPLASH_ED="--ed"
if [ -f "$DATA/splash.png" ]; then python3 "$HERE/tools/make_splash.py" $SPLASH_ED "$DATA/splash.png" "$ROMS/IMAGE.RAW"
else                               python3 "$HERE/tools/make_splash.py" $SPLASH_ED - "$ROMS/IMAGE.RAW"; fi
echo "==> SH2 loader"
cd "$HERE/cd32x/sh2" && make -f Makefile.cdloader clean > /dev/null \
  && make -f Makefile.cdloader LOADER_DEFS="-DCDL_TARGET_OPENLARA=0 -DCDL_SPLASH=$CDL_SPLASH -DCDL_D32XR_PAGE=$PAGE$CDL_CHECK"
echo "==> Sub-CPU and 68000 listener"
cd "$HERE/cd32x/subcpu" && make clean > /dev/null \
  && make cd CART_DEFS=-DCART_PAGED GAME_DEFS="-DD32XR_CD=$PAGE" VOLID=DOOM_CD32X EXTRA_DIR="$DISC"
ISO="$HERE/cd32x/subcpu/CDROMPlayer.iso"
grep -a -q "SH2-D32XR-CD-M1-LOADER" "$ISO" || { echo "*** the disc does not hold the D32XR loader - stopping"; exit 1; }
for f in APP.BIN CDLOADER.BIN D32XR.32X IMAGE.RAW SOUNDS.WAD ${SIGILONLY:-DOOM.WAD} VIDEO/IDLOGO.ROQ; do
  [ "$f" = 1 ] && continue
  [ -f "$HERE/cd32x/subcpu/cd/$f" ] || { echo "*** $f is not on the disc - stopping"; exit 1; }
done
cmp -s "$HERE/cd32x/subcpu/cd/D32XR.32X" "$ROMS/D32XR.32X" || { echo "*** the disc has an old game - stopping"; exit 1; }
MIXISO=CDROMPlayer.iso
else
# CARTCD=1: the cartridge ROM and the disc's data track (above)
echo "==> the cartridge ROM: D32XR's own cartridge build${PAIN:+, with the Pain Elemental}${FIRE:+, with the title fire}"
DRAWDIST="${DRAWDIST:-}" IWAD="$IWAD" CDONLY="$CDONLY" bash "$HERE/tools/build_game.sh" "$HERE/build/$NAME.32x"
SIZE=$(stat -c %s "$HERE/build/$NAME.32x")
[ "$SIZE" -le 4194304 ] || { echo "*** the ROM is $SIZE bytes, more than the 32X's 4 MB - stopping"; exit 1; }
echo "==> the disc's data track: the WADs, the sounds and the video the cartridge reads (no boot stack)"
MIXISO="$HERE/build/$NAME.iso"
genisoimage -quiet -sysid "SEGA SEGACD" -volid "DOOM CD32X FUSION" -full-iso9660-filenames -l -o "$MIXISO" "$DISC"
fi

echo "==> CD audio"
MUS="$HERE/build/music"; rm -rf "$MUS"; mkdir -p "$MUS"
# the CD audio tracks: the soundtrack of DOOM, DOOM II, Resurrection and Plutonia (the music option
# CD), numbered as Fusion's WADs number them (README "CD audio"): data/music/Track02.wav ...
IDKFA="${IDKFA:-$HERE/DOOM CD32X FUSION V3 with IDKFA Soundtrack/DOOM CD32X FUSION V3 with IDKFA Soundtrack.cue}"
if [ "$MUSIC" = sigil ]; then
  # the SIGIL CD audio disc: SIGIL's songs on tracks 2-12, SIGIL II's on 13-23 - the albums
  # (Buckethead, THORR: data/sigil_albums, tools/make_sigil_albums.py) if made, else the OPL
  # renders (data/sigil_cdda, tools/make_sigil_cdda.sh); SIGILCDDA=<folder> for another
  SCD="${SIGILCDDA:-$DATA/sigil_albums}"; [ -f "$SCD/Track23.wav" ] || SCD="$DATA/sigil_cdda"
  ls "$SCD"/Track*.wav > /dev/null 2>&1 || { echo "*** MUSIC=sigil needs data/sigil_albums or data/sigil_cdda Track02-23.wav"; exit 1; }
  cp "$SCD"/Track*.wav "$MUS"/
  echo "    SIGIL's CD audio from ${SCD#$HERE/}"
  echo "    $(ls "$MUS" | wc -l) audio tracks: SIGIL's and SIGIL II's songs"
elif ls "$DATA"/music/Track*.wav > /dev/null 2>&1; then
  cp "$DATA"/music/Track*.wav "$MUS"/
  echo "    $(ls "$MUS" | wc -l) audio tracks from data/music"
elif [ -f "$IDKFA" ]; then
  # Fusion's IDKFA soundtrack, its tracks 2-26 exactly as on that disc (IDKFA=<cue> for another)
  python3 "$HERE/tools/extract_cue_audio.py" "$IDKFA" "$MUS"
else
  python3 - "$MUS/Track02.wav" <<'PY'
import sys, wave
w = wave.open(sys.argv[1], "wb"); w.setnchannels(2); w.setsampwidth(2); w.setframerate(44100)
w.writeframes(bytes(4 * 44100 * 2)); w.close()
PY
  echo "    no data/music/Track*.wav: one silent audio track"
fi
# no gaps between the audio tracks (like the IDKFA disc's cue): 2 s each would cost 7 MB
cd "$HERE/cd32x/subcpu" && python3 make_mixed_cd2.py "$MIXISO" "$MUS"/Track*.wav --pregap 0 --out "$NAME"
SECTORS=$(( $(stat -c %s "$NAME.bin") / 2352 ))
printf "    the disc: %d sectors = %d:%02d of an 80:00 CD\n" $SECTORS $((SECTORS / 4500)) $((SECTORS % 4500 / 75))
[ $SECTORS -le 359849 ] || echo "*** WARNING: longer than an 80-minute CD ($SECTORS > 359849 sectors)"
mkdir -p "$HERE/discs/$NAME" && mv -f "$NAME.bin" "$NAME.cue" "$HERE/discs/$NAME/"
echo
echo "==> done: discs/$NAME/$NAME.cue (with its .bin)"
if [ -n "${CARTX:-}" ]; then
  XD="$HERE/discs/$NAME"; rm -rf "$XD"; mkdir -p "$XD/DOOM32X_SDFX"
  cp "$HERE/build/$NAME.32x" "$XD/DOOM32X_SDFX/"    # (the owner, 23 Dec 2026: the .32x ships in the folder)
  python3 "$HERE/tools/make_sd_dir.py" "$DISC" "$XD/DOOM32X_SDFX"
  python3 "$HERE/tools/make_x7sav.py" "$XD/DOOM32X_SDFX/DOOM32X.SAV"
  [ -f "$DISC/VIDEO/IDLOGO.ROQ" ] && cp "$DISC/VIDEO/IDLOGO.ROQ" "$XD/DOOM32X_SDFX/IDLOGO.ROQ"    # the FMV intro (X7 V6)
  echo "==> the SD card (Mega EverDrive X7): discs/$NAME/DOOM32X_SDFX/ to the card's root (the game, $NAME.32x, is in it)"
  exit 0
fi
if [ -n "${CARTSD:-}" ]; then
  SDF="$HERE/discs/$NAME/DOOM32X_SDFX"
  rm -rf "$SDF"; mkdir -p "$SDF"
  cp "$HERE/build/$NAME.32x" "$SDF/"    # (the owner, 23 Dec 2026: the .32x ships in the folder; mega-pro.rbf beside it)
  python3 "$HERE/tools/make_sd_dir.py" "$DISC" "$SDF"
  # the FMV intro (V12): beside the WADs, not in DIR.BIN (the menu's list); without the file the game starts at the menu
  [ -f "$DISC/VIDEO/IDLOGO.ROQ" ] && cp "$DISC/VIDEO/IDLOGO.ROQ" "$SDF/IDLOGO.ROQ"
  # fpga/doomsfx: the FPGA's sounds (SFXBANK.BIN, from this build's SOUNDS.WAD) and its core's command window - the ROM
  # must end below cart 0x3FFC00 (the core answers reads from there on)
  python3 "$HERE/fpga/doomsfx/tools/make_sfxbank.py" "$DISC/SOUNDS.WAD" "$SDF/SFXBANK.BIN" || { echo "*** SFXBANK.BIN failed"; exit 1; }
  # the sound packs (22 Dec 2026, the owner: a choice in the Audio options, not with a Sega CD): data/sfxpacks/pk/*.wad
  # (Perkristian's) -> SFXPK.BIN, data/sfxpacks/brutal/ (Brutal Pack's DSxxx files, taken from its .pk3) -> SFXBR.BIN
  PKW="$(ls "$DATA"/sfxpacks/pk/*.wad 2>/dev/null | head -1)"
  [ -n "$PKW" ] && { python3 "$HERE/fpga/doomsfx/tools/make_sfxbank.py" --pack "$PKW" "$DISC/SOUNDS.WAD" "$SDF/SFXPK.BIN" || { echo "*** SFXPK.BIN failed"; exit 1; }; }
  [ -d "$DATA/sfxpacks/brutal" ] && { python3 "$HERE/fpga/doomsfx/tools/make_sfxbank.py" --pack "$DATA/sfxpacks/brutal" "$DISC/SOUNDS.WAD" "$SDF/SFXBR.BIN" || { echo "*** SFXBR.BIN failed"; exit 1; }; }
  # fpga/doomsfx kit 3: the disc's CD audio tracks as MUSnn.BIN, for the FPGA's music voice when no disc is in a Sega CD
  python3 "$HERE/fpga/doomsfx/tools/make_music.py" "$HERE/discs/$NAME/$NAME.cue" "$SDF" || { echo "*** MUSnn.BIN failed"; exit 1; }
  python3 - "$SDF/$NAME.32x" <<'PYEOF' || exit 1
import sys
d = open(sys.argv[1], 'rb').read()
end = max((i for i in range(len(d) - 1, 0x300000, -1) if d[i]), default=0)
if end >= 0x3FFC00:
    sys.exit('*** the ROM ends at 0x%06X, in the FPGA sound core\'s window (0x3FFC00): it would never be read' % end)
print('    the ROM ends at 0x%06X, below the sound core\'s window (0x3FFC00)' % end)
PYEOF
  [ -f "$HERE/fpga/doomsfx/quartus/mega-pro.rbf" ] && cp "$HERE/fpga/doomsfx/quartus/mega-pro.rbf" "$SDF/"
  echo "==> the SD card (Mega EverDrive PRO): discs/$NAME/DOOM32X_SDFX/ to the card's root (the WADs, SOUNDS.WAD,"
  echo "    SFXBANK.BIN, MUSnn.BIN), the game, $NAME.32x, and mega-pro.rbf (fpga/doomsfx) are all in it; no .cue there."
  echo "    A Sega CD with a disc in its drive plays that disc's CD music; without one the FPGA plays MUSnn.BIN."
  exit 0
fi
if [ -n "${CARTCD:-}" ]; then
  cp "$HERE/build/$NAME.32x" "$HERE/discs/$NAME/"
  echo "==> the cartridge: discs/$NAME/$NAME.32x - copy it to the flash cart's SD card and start it from the menu,"
  echo "    with the disc above in the Sega CD (the 32X and the Sega CD both attached)"
  exit 0
fi

# EDCD=1 (MODE1-1, CD32X BootCamp docs/12): EDCD_DOOM.32X, made by the BootCamp's edboot/build_edcd.sh
# around this disc's Sub-CPU program built a second time for the cartridge boot (MODE1=1 M1PAGE=1, in a
# copy of cd32x/subcpu: the disc keeps the normal program)
if [ "${EDCD:-0}" = 1 ]; then
  BC="${BOOTCAMP:-$HERE/../CD32X-BootCamp}"
  [ -f "$BC/edboot/build_edcd.sh" ] || { echo "*** EDCD=1 needs the CD32X BootCamp next to this folder (or BOOTCAMP=<folder>): not at $BC"; exit 1; }
  echo "==> $EDCD_32X: the disc started from the EverDrive PRO (cartridge boot)"
  T=$(mktemp -d); mkdir -p "$T/subcpu/ROMS" "$T/sh2"
  find "$HERE/cd32x/subcpu" -maxdepth 1 -type f -exec cp {} "$T/subcpu/" \;
  cp "$HERE/cd32x/sh2/CDLOADER.32x" "$T/sh2/"
  ( cd "$T/subcpu" && make clean > /dev/null && make CDROMPlayer.bin MODE1=1 M1CTRL0=0x8000 M1PAGE=1 $EDSAVE_M1 CART_DEFS="-DCART_PAGED$EDSAVE_DEFS" GAME_DEFS="-DD32XR_CD=$PAGE" > "$T/mode1.log" 2>&1 ) \
    || { tail -20 "$T/mode1.log"; echo "*** the MODE1 Sub-CPU program did not build"; exit 1; }
  echo "    MODE1 program: M1PAGE=1 ${EDSAVE_M1:-(no M1SAVE)} CART_DEFS=\"-DCART_PAGED$EDSAVE_DEFS\"${EDCD_SAVE:+, EDCD_SAVE=$EDCD_SAVE (the RA header)}"
  bash "$BC/edboot/build_edcd.sh" "$T/subcpu/CDROMPlayer.bin" "$HERE/cd32x/sh2/CDLOADER.32x" "$HERE/cd32x/subcpu/$EDCD_32X"
  rm -rf "$T"
  echo "==> $EDCD_32X: $HERE/cd32x/subcpu/$EDCD_32X - copy it to the EverDrive's SD card and start it from the menu"
  echo "    with the disc above in the Sega CD (not \"Run Mega-CD\")"
fi
