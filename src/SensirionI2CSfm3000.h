// Adapted from the Sensirion-generated SFM3000 driver.
/*
 * Copyright (c) 2021, Sensirion AG
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * * Redistributions of source code must retain the above copyright notice, this
 *   list of conditions and the following disclaimer.
 *
 * * Redistributions in binary form must reproduce the above copyright notice,
 *   this list of conditions and the following disclaimer in the documentation
 *   and/or other materials provided with the distribution.
 *
 * * Neither the name of Sensirion AG nor the names of its
 *   contributors may be used to endorse or promote products derived from
 *   this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef SENSIRIONI2CSFM3000_H
#define SENSIRIONI2CSFM3000_H

#define SFM300_I2C_ADDRESS_0 0x40

#include <Wire.h>

#include <SensirionCore.h>

class SensirionI2CSfm3000 {

  public:
    SensirionI2CSfm3000();
    /**
     * begin() - Initializes the SensirionI2CSfm3000 class.
     *
     * @param i2cBus Arduino stream object to use for communication.
     * @param i2cAddress address of your sensor, depends on SFM3000
     *
     */
    void begin(TwoWire& i2cBus, uint8_t i2cAddress);

    /**
     * startContinuousMeasurement() - Starts continuous flow measurement.
     *
     * @note The sensor updates continuously after acknowledging this command.
     * Reissuing it selects the flow result register after a metadata read.
     *
     * @return 0 on success, an error code otherwise
     */
    uint16_t startContinuousMeasurement(void);

    /**
     * readMeasurementRaw() - Reads and checks one flow result. Start flow
     * first, and allow at least 500 microseconds between read attempts.
     *
     * @param flowRaw The digital calibrated flow signal.
     * The integer value can be converted to the physical value by
     * dividing it by the scale factor. flow = (flowRaw - offset) / scale factor
     *
     * @return 0 on success, an error code otherwise
     */
    uint16_t readMeasurementRaw(uint16_t& flowRaw);

    /**
     * readMeasurement() - Wrapper for readMeasurementRaw() returning
     * sensor values in physical units.
     *
     * @param flow calibrated flow value
     * @param scalingFactor scaling factor as retrieved from datasheet
     * @param offset flow offset as retrieved from datasheet
     * @return 0 on success, an error code otherwise
     */
    uint16_t readMeasurement(float& flow, float scalingFactor, float offset);

    /**
     * readSerialNumber() - Read the serial number and stop flow measurement.
     *
     * @param serialNumber 32-bit unique serial number listed on the sensor
     *
     * @return 0 on success, an error code otherwise
     */
    uint16_t readSerialNumber(uint32_t& serialNumber);

    // Read the factory article number. Start flow again after this command.
    uint16_t readArticleNumber(uint32_t& articleNumber);

    // Read the factory scale and offset. Both outputs are updated on success.
    // Start flow again after this command.
    uint16_t readFlowCalibration(uint16_t& scaleFactor, uint16_t& offset);

    // Reset and wait for the sensor to reboot. The next start discards
    // the first conversion. The I2C bus and address stay configured.
    uint16_t softReset();

  private:
    friend class SensirionI2CSfm3300D;
    void bindBus(TwoWire& i2cBus, uint8_t i2cAddress, bool needsStartup);
    uint16_t startFlow(uint16_t warmupMs);
    uint16_t sendCommand(uint16_t command);
    uint16_t readRegister(uint16_t command, uint16_t& result);
    uint16_t readWord(uint16_t& result);

    TwoWire* _i2cBus = nullptr;
    uint8_t _i2cAddress = 0x0;
    bool _measuring = false;
    bool _needsStartup = false;
};

#endif /* SENSIRIONI2CSFM3000_H */
