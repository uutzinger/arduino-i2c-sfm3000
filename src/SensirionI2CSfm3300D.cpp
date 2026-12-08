#include "SensirionI2CSfm3300D.h"

#include <Arduino.h>

uint16_t SensirionI2CSfm3300D::begin(TwoWire& i2cBus) {
    _sensor.begin(i2cBus, SFM300_I2C_ADDRESS_0);
    delay(100);

    const uint16_t error = _sensor.startContinuousMeasurement();
    if (error) {
        return error;
    }

    delay(100);
    uint16_t discarded;
    // The first result after reset is invalid and the sensor can NACK it.
    (void)_sensor.readMeasurementRaw(discarded);
    delay(100);

    return _sensor.startContinuousMeasurement();
}

uint16_t SensirionI2CSfm3300D::readMeasurement(float& flow) {
    return _sensor.readMeasurement(flow, 120.0f, 32768.0f);
}
