#ifndef SENSIRIONI2CSFM3300D_H
#define SENSIRIONI2CSFM3300D_H

#include "SensirionI2CSfm3000.h"

class SensirionI2CSfm3300D {
  public:
    // Waits for power-up and starts measurement at the default address.
    uint16_t begin(TwoWire& i2cBus);

    // Bind to an initialized bus, then allow time for sensor power-up.
    // Call startContinuousMeasurement() before reading flow.
    void begin(TwoWire& i2cBus, uint8_t i2cAddress);

    // The first start after begin(), a metadata read, or reset waits
    // for the sensor to settle, discards a read, and reissues the start
    // command.
    uint16_t startContinuousMeasurement();

    // Read the sensor serial number and leave flow stopped. Call
    // startContinuousMeasurement() before resuming flow reads.
    uint16_t readSerialNumber(uint32_t& serialNumber);

    // Read factory metadata and leave flow stopped. Outputs change on success.
    uint16_t readArticleNumber(uint32_t& articleNumber);
    uint16_t readFlowCalibration(uint16_t& scaleFactor, uint16_t& offset);

    // Reset and wait for reboot. Call startContinuousMeasurement() afterward.
    uint16_t softReset();

    // Read CRC-checked raw or scaled flow. Allow at least 500 us between
    // read attempts. Errors leave the output unchanged.
    uint16_t readMeasurementRaw(uint16_t& flowRaw);
    uint16_t readMeasurement(float& flow, float scalingFactor, float offset);

    // Use the SFM3300-D factory air calibration and return flow in slm.
    uint16_t readMeasurement(float& flow);

  private:
    SensirionI2CSfm3000 _sensor;
};

#endif
