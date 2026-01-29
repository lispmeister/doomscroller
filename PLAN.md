# Plan: iOS Doomscroller

## Build Cycle Commit Policy

We consider each successful build cycle (after compile succeeds, before uploading code to a device) a snapshot event. We will commit all current code to the working tree and use a descriptive commit message that explains the context of our changes.

## Overview

Bare bones BLE HID scroll wheel for iOS. Uses `BLEHidAdafruit` library's built-in `mouseScroll()` method which iOS supports via AssistiveTouch.

## Current Status

- BLE HID connection to iOS: **Working**
- Scroll events received by iOS: **Working**
- Hardware scroll wheel input: **Not yet integrated**

## Hardware

- **Board:** Seeed XIAO nRF52840 Sense
- **Scroll Input:** TBD (rotary encoder)

## iOS Requirements

- AssistiveTouch must be enabled: Settings > Accessibility > Touch > AssistiveTouch
- A circular pointer cursor will appear on screen when connected (this is normal)

## Implementation

### BLE HID Setup

Using `BLEHidAdafruit` which provides iOS-compatible HID descriptors out of the box:

```cpp
BLEHidAdafruit blehid;

void scroll_iOS(int8_t wheel_delta) {
  blehid.mouseScroll(wheel_delta);
}
```

### Remaining Work

1. Integrate rotary encoder hardware input
2. Map encoder rotation to scroll delta
3. Tune scroll sensitivity

## Files

| File | Purpose |
|------|---------|
| `doomscroller.ino` | Main sketch with BLE HID and scroll logic |

## Build & Flash

```bash
arduino-cli compile -b Seeeduino:nrf52:xiaonRF52840Sense --warnings none /Users/fix/projects/embedder/doomscroller
arduino-cli upload -b Seeeduino:nrf52:xiaonRF52840Sense -p /dev/cu.usbmodem1101 /Users/fix/projects/embedder/doomscroller
```

IMPORTANT: Always read the file PROJECT-BOOTSTRAP.md when starting a new session.
