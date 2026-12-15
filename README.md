# VW-200 Pseudo-Emulator for M5Stack Tab5

A pseudo-emulator for the IBM ChipCard VW-200 (1990s PDA) that runs on the
M5Stack Tab5. It loads user programs in `.psa` format (Motorola
S-record) from the TF card and runs them on a from-scratch S1C88 CPU
core with a high-level reimplementation of the VW-200 system API.
No IBM ROM/BIOS code and no program images are included.

日本語の説明は [README_VW200EMU.md](README_VW200EMU.md) を参照してください。

## Features

- File selector: lists `*.psa` in `/` and `/VW200EMU/` on the TF card
- Per-program SRAM persistence in `/VW200EMU/<name>.srm` (128 KB),
  restored on launch and written back periodically and on exit
- Keypad following the original layout: 10-key block on the left,
  4-direction cross with centre OK on the right
- Portrait (LCD x3, keys below) and landscape (LCD x2 left, keys
  right) modes, switchable at any time with the ROTATE key
- Square-wave sound approximation, SOUND on/off key

## Build

Arduino IDE with the M5Stack Tab5 board package and M5Unified /
M5GFX libraries. Open `vw200emu_tab5.ino`, select the Tab5 board,
and upload. Put `.psa` files on a FAT32 TF card (root or
`/VW200EMU/`) and insert it before powering on.

## Verified programs

- ChipRouge alpha5 (`VWROUGE.PSA`) — host-verified identical LCD/SRAM
  state to the embedded-image build at five checkpoints
  https://www.asahi-net.or.jp/~qx5k-iskw/chipcard/index.html
- EAT MAN Ver 2.20 (`VWEAT220.PSA`) — title, start, movement, scoring
  https://www.asahi-net.or.jp/~qx5k-iskw/chipcard/index.html

Program files are not distributed with this project; use your own
copies. Only run programs you have the right to use.

## Limitations

- Substitute font ROM generated from Noto Sans CJK; glyph shapes
  differ slightly from real hardware (see NOTICE)
- Sound is an approximation from register writes
- Not verified on a real VW-200; some system APIs are stubbed

## License

MIT (see LICENSE). The bundled substitute font data is derived from
Noto Sans CJK under the SIL Open Font License 1.1 (see NOTICE).
"IBM", "ChipCard" and "VW-200" are trademarks of their respective
owners; this project is not affiliated with or endorsed by IBM.
The screen design is an original interpretation and does not copy
any product's trade dress, logos, or artwork.
