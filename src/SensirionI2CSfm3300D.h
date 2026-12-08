#ifndef SENSIRIONI2CSFM3300D_H
#define SENSIRIONI2CSFM3300D_H

#include "SensirionI2CSfm3000.h"

class SensirionI2CSfm3300D {
  public:
    // Call after initializing Wire and enabling the sensor's power supply.
    // Waits for power-up and discards the first conversion before starting
    // continuous flow measurement. Returns a Sensirion error code or zero.
    uint16_t begin(TwoWire& i2cBus);

    // Reads CRC-checked air flow in standard liters per minute. Call after
    // successful begin() and allow at least 500 us between read attempts.
    // An error leaves flow unchanged.
    uint16_t readMeasurement(float& flow);

  private:
    SensirionI2CSfm3000 _sensor;
};

#endif
