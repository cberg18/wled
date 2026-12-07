# Standing Desk Usermod (Upsy Desky)

Ports the [Upsy Desky](https://github.com/tjhorner/upsy-desky) and [esphome-standing-desk](https://github.com/tjhorner/esphome-standing-desk) firmware to WLED as a v2 usermod.

## Hardware & Default Pins (Upsy Desky ESP32)

| Function | Default GPIO | Notes |
|---|---|---|
| UART RX | `17` | 9600 baud 8N1 from desk controller |
| UART TX | `16` | Sends `0x00` wake byte on boot/detect |
| Move Up | `21` | Active-LOW (`LOW` = active, `HIGH` = idle) |
| Move Down | `22` | Active-LOW (`LOW` = active, `HIGH` = idle) |
| Preset Bit 1 | `21` | Shared with Move Up on Upsy Desky PCB |
| Preset Bit 2 | `22` | Shared with Move Down on Upsy Desky PCB |
| Preset Bit 4 | `19` | Active-LOW |
| Preset M | `18` | Active-LOW (store preset) |

## Height Decoders & Auto-Detection

The desk controller streams height frames over UART at `9600` baud (`8N1`). Configure the `decoder` setting in WLED's **Usermod Settings** page (or in `/cfg.json` under `um.StandingDesk.decoder`):

| Value | Variant | Protocol Details |
|---|---|---|
| `0` | **Auto-detect** (default) | Sends a `0x00` wake byte and cycles through `Jarvis` → `Uplift` → `Omnidesk` (1 second per decoder) until a valid height packet is decoded, then persists the detected variant to `/cfg.json`. |
| `1` | **Jarvis** | Framed `0xF2 0xF2 <cmd> <len> <args...> <checksum> 0x7E` packets; `HEIGHT` (`0x01`) reports tenths in big-endian `argv[0..1]`. |
| `2` | **Uplift** | 4-byte frames `0x01 0x01 <hi> <lo>` where `<hi>` is `0x00` or `0x01` and height is `((hi << 8) | lo) / 10.0`. |
| `3` | **Omnidesk** | Extends Uplift framing (`0x01 0x01 <hi> <lo>`) to also accept `<hi>` values `0x02`, `0x03`, and `0x04` (centimeter-range controllers). |

If auto-detection fails (for example, the desk controller was asleep), wake the desk by tapping a physical keypad button or trigger re-detection via:
- `POST /api/desk/detect`
- `POST /json/state` with `{"StandingDesk":{"cmd":"detect"}}` (or `"wake"` to only send `0x00` on TX)

## State Persistence & WLED JSON API

State is persisted in `/cfg.json` via WLED's internal `addToConfig()` / `readFromConfig()` (`configNeedsWrite = true` debounced in `loop()`), and exposed in `/json/state` and presets via `addToJsonState()` / `readFromJsonState()` under `"StandingDesk"`:

```json
{
  "StandingDesk": {
    "target": 40.5
  }
}
```

Supported keys in `/json/state` under `"StandingDesk"`:
- `target` / `height` (number): move to target height (clamped to `[min, max]`)
- `delta` (number): move incrementally from current/target height
- `cmd` (string): `"up"`, `"down"`, `"stop"`, `"detect"`, `"wake"`
- `preset` (1–4) and optional `save` (bool): recall or store hardware preset

## HTTP REST Endpoints

- `GET /api/desk/height` (alias `GET /api/desk/status`) — returns current height, target, bounds, step, moving state, direction, and decoder.
- `POST /api/desk/height` — sets target height (`{"height": 42.0}` or `?height=42.0`).
- `POST /api/desk/up` (alias `POST /api/desk/raise`) — raises incrementally by `stepSize` or optional `{"step": 1.0}` / `?step=1.0`.
- `POST /api/desk/down` (alias `POST /api/desk/lower`) — lowers incrementally by `stepSize` or optional `{"step": 1.0}` / `?step=1.0`.
- `POST /api/desk/stop` — stops movement immediately.
- `POST /api/desk/preset` — recalls/saves hardware preset (`{"preset": 1, "save": false}`).
- `POST /api/desk/detect` — sends wake byte and restarts decoder auto-detection.

### `curl` Examples

Replace `wled.local` with your device IP or mDNS hostname:

```bash
# Get current height and desk state
curl -s http://wled.local/api/desk/height

# Set target height (JSON body or query parameter)
curl -s -X POST http://wled.local/api/desk/height \
  -H "Content-Type: application/json" \
  -d '{"height": 42.0}'
curl -s -X POST "http://wled.local/api/desk/height?height=42.0"

# Raise or lower incrementally (uses configured stepSize by default, or pass step/delta)
curl -s -X POST http://wled.local/api/desk/up
curl -s -X POST http://wled.local/api/desk/up \
  -H "Content-Type: application/json" \
  -d '{"step": 1.0}'
curl -s -X POST "http://wled.local/api/desk/down?step=0.5"

# Stop movement immediately
curl -s -X POST http://wled.local/api/desk/stop

# Recall or save hardware preset (1-4)
curl -s -X POST http://wled.local/api/desk/preset \
  -H "Content-Type: application/json" \
  -d '{"preset": 1}'
curl -s -X POST http://wled.local/api/desk/preset \
  -H "Content-Type: application/json" \
  -d '{"preset": 2, "save": true}'

# Wake desk and re-run decoder auto-detection
curl -s -X POST http://wled.local/api/desk/detect

# Read or update via WLED's built-in /json/state API
curl -s http://wled.local/json/state
curl -s -X POST http://wled.local/json/state \
  -H "Content-Type: application/json" \
  -d '{"StandingDesk":{"target":40.5}}'
curl -s -X POST http://wled.local/json/state \
  -H "Content-Type: application/json" \
  -d '{"StandingDesk":{"cmd":"up"}}'
```

## Building

Add `standing_desk` to `custom_usermods` in `platformio_override.ini` (or build `pio run -e usermods`), after running `npm run build`.
