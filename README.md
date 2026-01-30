# Doomscroller (iOS/macOS Fork)

A BLE scroll wheel peripheral for iOS and macOS devices. Uses a MagAlpha magnetic rotary encoder to send mouse scroll events via Bluetooth HID.

> **Note:** This is a fork of the [original DOOMSCROLLER](https://github.com/Andrew-McCall/doomscroller) created by Andrew McCalip. This fork only supports iOS and macOS devices. For Android and Windows support, see the original repository.

## Features

- Bluetooth Low Energy HID mouse (scroll wheel only)
- MagAlpha magnetic angle sensor with hardware low-pass filtering
- Software noise filtering with moving averages and velocity deadzone
- Works with iOS AssistiveTouch pointer support

## Hardware

- **MCU**: Seeed XIAO nRF52840 Sense
- **Sensor**: MPS MagAlpha magnetic rotary encoder (SPI)
- **Interface**: Bluetooth Low Energy HID (Mouse)

## Setup

### Prerequisites

Install the Arduino CLI or Arduino IDE with the following:

1. **Add Seeed board support**

   In Arduino IDE: Go to **File > Preferences**, add this URL to "Additional Boards Manager URLs":
   ```
   https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json
   ```

   Or with Arduino CLI:
   ```bash
   arduino-cli config add board_manager.additional_urls https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json
   arduino-cli core update-index
   arduino-cli core install Seeeduino:nrf52
   ```

2. **Install required libraries**

   In Arduino IDE: Open **Sketch > Include Library > Manage Libraries** and install:
   - MagAlpha
   - MovingAveragePlus

   Or with Arduino CLI:
   ```bash
   arduino-cli lib install MagAlpha MovingAveragePlus
   ```

3. **Install nrfutil** (required for flashing)
   ```bash
   pip3 install adafruit-nrfutil
   ```

### Build

```bash
arduino-cli compile -b Seeeduino:nrf52:xiaonRF52840Sense doomscroller
```

### Flash

1. Connect the Doomscroller via USB-C
2. Find the serial port (e.g., `/dev/cu.usbmodem1101` on macOS, `COM3` on Windows)
3. Upload:
   ```bash
   arduino-cli upload -b Seeeduino:nrf52:xiaonRF52840Sense -p /dev/cu.usbmodem1101 doomscroller
   ```

If upload fails with a DFU error, put the device in bootloader mode by double-tapping the reset button, then retry.

## iOS Pairing

1. On your iPhone/iPad, go to **Settings > Accessibility > Touch**
2. Enable **AssistiveTouch**
3. Tap **Devices > Bluetooth Devices**
4. Power on the Doomscroller (it starts advertising automatically)
5. Select "Doomscroller" from the Bluetooth device list

A circular pointer cursor will appear on screen when connected. This is normal behavior for iOS mouse input via AssistiveTouch.

## Adjusting Scroll Behavior

Edit the tuning parameters at the top of `doomscroller.ino`:

```cpp
const double SCROLL_THRESHOLD = 0.22;     // Min velocity to start scrolling (deadzone)
const double SCROLL_VEL_MAX = 8.0;        // Max velocity cap
const double SCROLL_SCALE = 11.0;         // Scroll speed gain factor
const double SCROLL_BASE_DISTANCE = 3.0;  // Min pixels to scroll
```

## Troubleshooting

### Device not appearing in Bluetooth list
- Check that the device is powered on
- Reset the device and wait for it to start advertising

### Not scrolling after pairing
- Verify AssistiveTouch is enabled in Settings > Accessibility > Touch
- Check that the device shows as connected in Devices > Bluetooth Devices

### Scroll direction is inverted
- Go to **Settings > General > Trackpad & Mouse**
- Toggle the "Natural Scrolling" setting

### Upload fails with DFU error
- Double-tap the reset button to enter bootloader mode
- The device will appear as a USB drive
- Retry the upload command

## License

See LICENSE file.
