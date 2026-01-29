# Doomscroller iOS BLE Scroll Device - Continuation Prompt

## Project Overview
Building a minimal BLE HID scroll wheel device on **Seeed XIAO nRF52840 Sense** that sends scroll events to iOS via Bluetooth using an MPS MagAlpha magnetic angle encoder.

## Current Branch
`feature/ios-support`

## Working Directory
`/Users/fix/projects/embedder/doomscroller`

## What's Been Accomplished
1. **BLE HID scrolling works on iOS** - using `BLEHidAdafruit` library with `mouseScroll()` method
2. **MagAlpha encoder integrated** - SPI communication working, angle readings coming through
3. **Noise filtering implemented** - MovingAveragePlus library with velocity threshold (deadzone)
4. **MagAlpha hardware filter configured** - 78Hz low-pass filter via register 14

## Current State
Latest commit (5d2df37) adds noise filtering based on original doomscroller reference code:
- 15-sample moving average for angle smoothing
- 10-sample moving average for velocity smoothing
- Velocity threshold of 0.22 as deadzone
- Hardware 78Hz low-pass filter on MagAlpha encoder

**Problem**: Last upload failed with DFU error. User needs to double-tap reset button or reconnect USB to enter bootloader mode before flashing.

## Hardware Configuration
- **Board**: Seeed XIAO nRF52840 Sense
- **Serial Port**: `/dev/cu.usbmodem1101`
- **Encoder**: MPS MagAlpha (SPI)
  - `SPI_SCLK_FREQUENCY`: 5000000 (5MHz)
  - `SPI_CS_PIN`: 0
  - `pin_MPS_enable`: 1
  - Register 14 = 0xB0 (78Hz filter)
  - Register 9 = 128 (reverse direction)
- **Libraries**: Adafruit Bluefruit, MagAlpha, MovingAveragePlus

## Key Files
- `doomscroller.ino` - Main sketch with BLE HID + encoder + moving average filtering
- `PLAN.md` - Project plan with commit policy

## Scroll Parameters (tunable)
```cpp
const double SCROLL_THRESHOLD = 0.22;  // Min velocity (deadzone)
const double SCROLL_VEL_MAX = 8.0;     // Max velocity cap
const double SCROLL_SCALE = 11.0;      // Scroll speed gain
const double SCROLL_BASE_DISTANCE = 3.0;  // Min scroll amount
```

## Build/Flash Commands
```bash
arduino-cli compile -b Seeeduino:nrf52:xiaonRF52840Sense --warnings none /Users/fix/projects/embedder/doomscroller
arduino-cli upload -b Seeeduino:nrf52:xiaonRF52840Sense -p /dev/cu.usbmodem1101 /Users/fix/projects/embedder/doomscroller
```

## CRITICAL: Commit Policy
**ALWAYS commit before flashing** per PLAN.md.

## Recent Commits (newest first)
```
5d2df37 - Add moving average filtering and velocity threshold for encoder noise reduction
6de69f3 - Add MagAlpha encoder integration for testing
b57dd26 - Refactor PLAN.md: remove Android/Windows references, focus on iOS-only implementation
df82f24 - Revert to BLEHidAdafruit with mouseScroll() and mouseMove() for iOS testing
```

## Reference Code
Original doomscroller implementation reviewed from https://github.com/lispmeister/doomscroller - provided noise filtering approach using MovingAveragePlus and velocity thresholds.

## Next Steps
1. **Flash the firmware** - User needs to put device in bootloader mode (double-tap reset)
2. **Test encoder with scroll wheel rotation** - verify larger velocity values with rotation
3. **Tune scroll parameters** - adjust threshold, scale, etc. for comfortable scrolling
4. **Test iOS scrolling** - verify scroll events work with AssistiveTouch enabled

## iOS Requirements
- AssistiveTouch must be enabled: Settings > Accessibility > Touch > AssistiveTouch
- Circular pointer cursor appears on screen when connected (normal behavior)

---

**Immediate action needed**: Put device in bootloader mode (double-tap reset button) and retry upload to test the new moving average filtering.
