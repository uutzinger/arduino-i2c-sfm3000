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

#include "SensirionI2CSfm3000.h"
#include "Arduino.h"
#include "SensirionCore.h"
#include <Wire.h>

namespace {
constexpr uint16_t kNotReady =
    ExecutionError | static_cast<uint16_t>(NoDataError);
constexpr uint16_t kResetMs = 100;
constexpr uint16_t kSfm3000WarmupMs = 30;
constexpr uint16_t kStartFlow = 0x1000;
}  // namespace

SensirionI2CSfm3000::SensirionI2CSfm3000() {
}

void SensirionI2CSfm3000::begin(TwoWire& i2cBus, uint8_t i2cAddress) {
    bindBus(i2cBus, i2cAddress, false);
}

void SensirionI2CSfm3000::bindBus(TwoWire& i2cBus, uint8_t i2cAddress,
                                  bool needsStartup) {
    _needsStartup = needsStartup;
    _i2cBus = &i2cBus;
    _i2cAddress = i2cAddress;
    _measuring = false;
}

uint16_t SensirionI2CSfm3000::sendCommand(uint16_t command) {
    if (_i2cBus == nullptr) {
        return kNotReady;
    }

    // An attempted write can change the sensor's selected register even on
    // error.
    _measuring = false;
    uint8_t buffer[2];
    auto frame = SensirionI2CTxFrame::createWithUInt16Command(
        command, buffer, sizeof(buffer), CRC31_00);
    return SensirionI2CCommunication::sendFrame(_i2cAddress, frame, *_i2cBus);
}

uint16_t SensirionI2CSfm3000::startContinuousMeasurement() {
    return startFlow(kSfm3000WarmupMs);
}

uint16_t SensirionI2CSfm3000::startFlow(uint16_t warmupMs) {
    if (_i2cBus == nullptr) {
        return kNotReady;
    }

    uint16_t error = sendCommand(kStartFlow);
    delay(1);
    if (error) {
        _needsStartup = true;
        return error;
    }

    if (_needsStartup) {
        delay(warmupMs);
        uint16_t discarded;
        // The first conversion can be invalid or NACKed.
        (void)readWord(discarded);
        delay(warmupMs);
        error = sendCommand(kStartFlow);
        delay(1);
        if (error) {
            return error;
        }
    }

    _needsStartup = false;
    _measuring = true;
    return NoError;
}

uint16_t SensirionI2CSfm3000::readWord(uint16_t& result) {
    uint8_t buffer[3];
    SensirionI2CRxFrame frame(buffer, sizeof(buffer));
    const uint16_t error = SensirionI2CCommunication::receiveFrame(
        _i2cAddress, sizeof(buffer), frame, *_i2cBus, CRC31_00);
    return error ? error : frame.getUInt16(result);
}

uint16_t SensirionI2CSfm3000::readMeasurementRaw(uint16_t& flowRaw) {
    return _measuring ? readWord(flowRaw) : kNotReady;
}

uint16_t SensirionI2CSfm3000::readMeasurement(float& flow, float scalingFactor,
                                              float offset) {
    uint16_t flowRaw;
    const uint16_t error = readMeasurementRaw(flowRaw);
    if (error) {
        return error;
    }

    flow = (static_cast<float>(flowRaw) - offset) / scalingFactor;
    return NoError;
}

uint16_t SensirionI2CSfm3000::readSerialNumber(uint32_t& serialNumber) {
    _needsStartup = true;
    const uint16_t error = sendCommand(0x31AE);
    if (error) {
        return error;
    }

    delay(1);
    uint8_t buffer[6];
    SensirionI2CRxFrame frame(buffer, sizeof(buffer));
    const uint16_t readError = SensirionI2CCommunication::receiveFrame(
        _i2cAddress, sizeof(buffer), frame, *_i2cBus, CRC31_00);
    return readError ? readError : frame.getUInt32(serialNumber);
}

uint16_t SensirionI2CSfm3000::readRegister(uint16_t command, uint16_t& result) {
    _needsStartup = true;
    const uint16_t error = sendCommand(command);
    if (error) {
        return error;
    }

    delay(1);
    return readWord(result);
}

uint16_t SensirionI2CSfm3000::readArticleNumber(uint32_t& articleNumber) {
    uint16_t upper;
    uint16_t lower;
    uint16_t error = readRegister(0x31E3, upper);
    if (!error) {
        error = readRegister(0x31E4, lower);
    }
    if (error) {
        return error;
    }

    articleNumber = (static_cast<uint32_t>(upper) << 16) | lower;
    return NoError;
}

uint16_t SensirionI2CSfm3000::readFlowCalibration(uint16_t& scaleFactor,
                                                  uint16_t& offset) {
    uint16_t readScale;
    uint16_t readOffset;
    uint16_t error = readRegister(0x30DE, readScale);
    if (!error) {
        error = readRegister(0x30DF, readOffset);
    }
    if (error) {
        return error;
    }

    scaleFactor = readScale;
    offset = readOffset;
    return NoError;
}

uint16_t SensirionI2CSfm3000::softReset() {
    const uint16_t error = sendCommand(0x2000);
    if (_i2cBus != nullptr) {
        // Complete the restart delay even if the transfer reports an error.
        _needsStartup = true;
        delay(kResetMs);
    }
    return error;
}
