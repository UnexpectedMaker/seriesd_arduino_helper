# Unexpected Maker Series[D] Arduino Helper Library

This is the Arduino/PlatformIO helper library for all the Unexpected Maker Series[D] boards - [Current lineup](https://unexpectedmaker.com/#series-d).

Examples can be found in the [examples directory](./examples/), these can also be loaded from the examples menu in the Arduino IDE.

## Selecting your Series[D] board

Apart from the EdgeS3[D] and FeatherS31[D], the Series[D] boards don't have their own [D] board listing in the Arduino boards list. Select the original board instead:

| Series[D] board | Board to select |
|---|---|
| TinyS3[D] | UM TinyS3 |
| ProS3[D] | UM PROS3 |
| FeatherS3[D] | UM FeatherS3 |
| TinyPICO[D] | UM TinyPICO |
| TinyC6[D] | UM TinyC6 |
| EdgeS3[D] | UM EdgeS3[D] |
| FeatherS31[D] | UM FeatherS31[D] |


## Installation

This library can be installed through the Arduino library manager or manually from github by following [the instructions here](https://docs.arduino.cc/software/ide-v1/tutorials/installing-libraries).

## List of functions

```c++

// Initializes all UM Series[D] board peripherals
void begin();

// Set LDO2 on or off
// Only available on the ProS3[D], FeatherS3[D] and FeatherS31[D]
void setLDO2Power(bool on);

// Set RGB LED power on or off (On ProS3[D], FeatherS3[D] and FeatherS31[D] it sets LDO2 on)
// Not available on the EdgeS3[D] 
void setPixelPower(bool on);

// Set RGB LED color
// Not available on the EdgeS3[D] 
void setPixelColor(uint8_t r, uint8_t g, uint8_t b);
void setPixelColor(uint32_t rgb);

// Set RGB LED brightness
// Not available on the EdgeS3[D] 
void setPixelBrightness(uint8_t brightness);

// Pack r,g,b (0-255) into a 32bit rgb color
static uint32_t color(uint8_t r, uint8_t g, uint8_t b);

// Convert a color wheel angle (0-255) to a 32bit rgb color
static uint32_t colorWheel(uint8_t pos);

// Set the blue LED on or off
// Only available on the FeatherS3[D] and FeatherS31[D]
void setBlueLED(bool on);

// Get the light sensor in volts (0-3.3)
// Only available on the FeatherS3[D] and FeatherS31[D]
float getLightSensorVoltage();

// Toggle the blue LED
// Only available on the FeatherS3[D] and FeatherS31[D]
void toggleBlueLED();

// Get the battery voltage in volts
// This function gets the voltage from the MAX17048
float getBatteryVoltage();

// Get the battery charge in percent
// This function gets the state of charge from the MAX17048
float getBatteryPercentage();

// Detect if VBUS (USB power) is present
// Not available on the EdgeS3[D] 
bool getVbusPresent();

// Set the RF Switch to external antenna
void setAntennaExternal(bool state);
```

## EdgeS3[D] only functions

```c++

// FXL6408 IO expander, broken out as XIO0 - XIO7
// Uses the TwoWire passed to FG_setup, or Wire if begin() is called first
bool IOX_begin();
void IOX_pinMode(uint8_t pin, uint8_t mode);
void IOX_digitalWrite(uint8_t pin, bool state);
bool IOX_digitalRead(uint8_t pin);
```

## FeatherS31[D] only functions

```c++

// USB modes for the USB-C connector: NONE (no VBUS), OTG, USJ (USB Serial JTAG)
// or UNKNOWN (VBUS present, no host seen on a USB peripheral that can be read)
enum class UMSeriesD::USBMode { NONE, OTG, USJ, UNKNOWN };

// Toggle the USB-C connector between USB OTG and USB Serial JTAG
void toggleUSBMode();

// Get the current USB mode
// USJ is reported when a host is connected to USB Serial JTAG (either USB Mode setting)
// OTG is only reported when the sketch is built with USB Mode set to USB-OTG (TinyUSB)
UMSeriesD::USBMode getUSBMode();

// Set the USB mode to OTG or USJ
// Only toggles if the current mode is known and different. Returns true if it toggled
bool setUSBMode(UMSeriesD::USBMode mode);
```
