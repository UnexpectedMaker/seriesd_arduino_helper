#include <UMSeriesD.h>

UMSeriesD umseriesd;

void setup()
{
    Serial.begin(115200);

    // Delay to allow native USB to kick in to get serial output
    delay(2000);

    // Initialize all board peripherals, call this first
    umseriesd.begin();

#if defined(ARDUINO_FEATHERS31D)
    // The ESP32-S31 ADC isn't supported in Arduino yet, so the light sensor
    // would only ever read 0. Say so once instead of printing zeros.
    Serial.println("Light sensor not available: ESP32-S31 ADC is not supported in Arduino yet");
#endif
}

void loop()
{
#if defined(ARDUINO_FEATHERS31D)
    // Nothing to read until ESP32-S31 ADC support is added
    return;
#endif

    // Light sensor voltage goes up to about 3.3v
    float light = umseriesd.getLightSensorVoltage();

    // View this with the arduino serial plotter (in the tools menu)
    Serial.println(light);

    delay(50);
}