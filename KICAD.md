# Esp8266-Led-Code — KiCad schematic spec

Format per Sir via TANZIO: KiCad source + PDF/PNG export. Prepare-only.

## Tooling status (checked 2026-12-29)

KiCad is **not installed** in Kanzio's VM (`kicad`, `kicad-cli`, `eeschema` not found), so no `.kicad_sch` was produced — a hand-written file could not be opened/verified/exported here and would risk being a faked native format. Remaining step: create the KiCad project from the exact spec below on a machine with KiCad, run ERC, then export PDF/PNG from KiCad and replace the interim exports.

Interim readable exports genuinely produced here from `schematic.svg` via LibreOffice: `schematic.pdf`, `schematic.png` (plus the SVG itself). These are **not** KiCad exports.

## KiCad recreation instructions (general)

1. New KiCad project named as the repo; single-sheet schematic, A4 landscape, title block: project name, date, "Prepare-only — not for fabrication".
2. Use generic/module symbols (no PCB footprints assigned unless Sir confirms a PCB): a rectangular module symbol per board/module below with exactly the named pins, `Device:R`/`Device:LED`/`Switch:SW_Push`/`power:GND`/`power:+3V3`/`power:+5V` where listed.
3. Wire exactly the net table below; add net labels as named; common GND net everywhere stated; power flags (PWR_FLAG) on supply nets to satisfy ERC.
4. Add text notes for every "TBC/unconfirmed" item — do not wire invented connections for them; leave those pins unconnected with no-connect markers and a note.
5. Run ERC, resolve/annotate every warning, export PDF (File > Plot) + PNG, verify exports open and match this spec pin-for-pin before any upload (Sir's explicit yes required for GitHub).

## Symbols / pins

- U1 ESP8266 NodeMCU 1.0/ESP-12E (exact variant TBC — module symbol): D2, D3, D5, D6, D7, D8, GND, USB_5V_IN; D1/D4 shown unconnected with no-connect markers + note
- R1–R6 220–330 ohm 1/4W (exact fitted value TBC, value field "220-330R TBC")
- D1–D6 LEDs 5mm (colour TBC): anode/cathode — **rename LED refs LED1–LED6 in KiCad to avoid clash with pin names D1–D8**
- J1 USB (Micro-USB per BOM, board variant TBC note)

## Net table (verified: Esp8266-Led-Code.ino ledPins={D2,D3,D5,D6,D7,D8}; README/Bom-v2.csv)

| Net | Connect |
|---|---|
| LED1..LED6 drive | U1.D2→R1→LED1.A; U1.D3→R2→LED2.A; U1.D5→R3→LED3.A; U1.D6→R4→LED4.A; U1.D7→R5→LED5.A; U1.D8→R6→LED6.A |
| GND | LED1.K–LED6.K (all cathodes) — U1.GND |
| +5V_USB | J1 — U1.USB_5V_IN |

Notes: D1 disconnected, D4 unmapped in code; no case used.
