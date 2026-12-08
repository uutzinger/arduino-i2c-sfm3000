#include "SensirionI2CSfm3300D.h"

#include <Arduino.h>

uint16_t SensirionI2CSfm3300D::begin(TwoWire& i2cBus) {
    begin(i2cBus, SFM300_I2C_ADDRESS_0);
    return startContinuousMeasurement();
}

void SensirionI2CSfm3300D::begin(TwoWire& i2cBus, uint8_t i2cAddress) {
    _sensor.bindBus(i2cBus, i2cAddress, true);
    delay(100);
}

uint16_t SensirionI2CSfm3300D::startContinuousMeasurement() {
    return _sensor.startFlow(100);
}

uint16_t SensirionI2CSfm3300D::readSerialNumber(uint32_t& serialNumber) {
    return _sensor.readSerialNumber(serialNumber);
}

uint16_t SensirionI2CSfm3300D::readArticleNumber(uint32_t& articleNumber) {
    return _sensor.readArticleNumber(articleNumber);
}

uint16_t SensirionI2CSfm3300D::readFlowCalibration(uint16_t& scaleFactor,
                                                   uint16_t& offset) {
    return _sensor.readFlowCalibration(scaleFactor, offset);
}

uint16_t SensirionI2CSfm3300D::softReset() {
    return _sensor.softReset();
}

uint16_t SensirionI2CSfm3300D::readMeasurementRaw(uint16_t& flowRaw) {
    return _sensor.readMeasurementRaw(flowRaw);
}

uint16_t SensirionI2CSfm3300D::readMeasurement(float& flow, float scalingFactor,
                                               float offset) {
    return _sensor.readMeasurement(flow, scalingFactor, offset);
}

uint16_t SensirionI2CSfm3300D::readMeasurement(float& flow) {
    return readMeasurement(flow, 120.0f, 32768.0f);
}
