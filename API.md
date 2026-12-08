# SFM3000 and SFM3300-D Arduino API

## Setup

Choose `SensirionI2CSfm3000` from `<SensirionI2CSfm3000.h>` for the SFM3000, or `SensirionI2CSfm3300D` from `<SensirionI2CSfm3300D.h>` for the SFM3300-D. Both use Sensirion Core and a caller-owned `TwoWire` instance. The application supplies sensor power, initializes the bus at up to 400 kHz, and serializes access if multiple tasks use it. Both sensors default to 7-bit address `0x40`, exposed as `SFM300_I2C_ADDRESS_0`. [SFM3000 datasheet](https://sensirion.com/media/documents/BA2F2B48/616681DC/Sensirion_Mass_Flow_Meters_SFM3000_Datasheet.pdf#page=3) · [SFM3300-D datasheet](https://sensirion.com/media/documents/8ECF0D28/62D13110/Sensirion_Datasheet_SFM3300-AW_SFM3300-D.pdf#page=3)

| Call | Available on | Behavior |
| --- | --- | --- |
| `void begin(TwoWire& bus, uint8_t address)` | Both | Bind the bus and address. The SFM3300-D wrapper waits 100 ms for power-up. For the SFM3000, allow up to 100 ms after power is stable before sending commands. |
| `uint16_t begin(TwoWire& bus)` | SFM3300-D | Bind at `0x40`, wait for power-up, and run the flow startup sequence. |
| `uint16_t startContinuousMeasurement()` | Both | Start flow or select its result register again. Required after the two-argument `begin()`, a metadata request, or a soft reset. |

The SFM3300-D wrapper primes the first start after binding, a metadata request, or reset. The SFM3000 driver preserves its direct start after binding and primes when restarting after a metadata request or reset. Priming waits for a conversion, discards a read, and reissues the start command. When starting an SFM3000 immediately after power-up without a metadata request, handle the initial invalid sample per Sensirion's startup sequence. [Timing and data format](https://sensirion.com/media/documents/BE7405C4/6AC34DFB/GF_AN_SFM-05_I2C_Functional_Description.pdf#page=5)

## Flow readings

| Call | Available on | Result |
| --- | --- | --- |
| `uint16_t readMeasurementRaw(uint16_t& raw)` | Both | The CRC-checked flow word as sent by the sensor. |
| `uint16_t readMeasurement(float& flow, float scaleFactor, float offset)` | Both | Signed flow calculated as `(raw - offset) / scaleFactor`. Supply the nonzero scale factor and offset for your sensor and gas calibration. |
| `uint16_t readMeasurement(float& flow)` | SFM3300-D | Air flow in standard liters per minute using a scale factor of 120 and an offset of 32768. |

Allow at least 500 µs between flow read attempts. If you request a result before one is ready, the sensor can NACK the read. The sensor performs its own temperature compensation, including for the raw flow word. For SFM3000 air, the datasheet specifies a scale factor of 140 and an offset of 32000. [SFM3xxx flow protocol](https://sensirion.com/media/documents/BE7405C4/6AC34DFB/GF_AN_SFM-05_I2C_Functional_Description.pdf#page=5) · [SFM3000 datasheet](https://sensirion.com/media/documents/BA2F2B48/616681DC/Sensirion_Mass_Flow_Meters_SFM3000_Datasheet.pdf#page=3)

## Factory information and reset

These calls are available on both classes. Read factory information before sampling, then cache it if you need to display it while capturing flow. After any of these requests, restart flow with `startContinuousMeasurement()`.

| Call | Command | Result |
| --- | --- | --- |
| `uint16_t readSerialNumber(uint32_t& serialNumber)` | `0x31AE` | The device's unique 32-bit serial number. |
| `uint16_t readArticleNumber(uint32_t& articleNumber)` | `0x31E3`, `0x31E4` | The 32-bit factory product identifier, assembled from the upper and lower words. |
| `uint16_t readFlowCalibration(uint16_t& scaleFactor, uint16_t& offset)` | `0x30DE`, `0x30DF` | The factory flow scale factor and offset. Supply them explicitly to the three-argument flow read when needed. |
| `uint16_t softReset()` | `0x2000` | Reset the sensor and allow 100 ms for reboot. The next start discards the first conversion. |

A sensor that stops responding on I²C may require a power cycle. After restoring power, initialize the driver again. [Sensirion command set and recovery guidance](https://sensirion.com/media/documents/BE7405C4/6AC34DFB/GF_AN_SFM-05_I2C_Functional_Description.pdf#page=9)

## Return values

Every `uint16_t` return is a status. Zero means success. A nonzero result indicates a Sensirion Core error, such as a NACK, incomplete frame, CRC mismatch, or a flow read attempted while measurement is stopped. Use `errorToString(status, buffer, sizeof(buffer))` from Sensirion Core to format the error. Read methods update their output arguments only on success. Calibration readback updates both values together.

## SFM3300-D example with serial number

```cpp
#include <SensirionI2CSfm3300D.h>

SensirionI2CSfm3300D sensor;
bool flowReady = false;

void setup() {
    Serial.begin(115200);
    Wire.begin();
    sensor.begin(Wire, SFM300_I2C_ADDRESS_0);

    uint32_t serialNumber;
    if (sensor.readSerialNumber(serialNumber) == 0) {
        Serial.println(serialNumber);
    }

    const uint16_t status = sensor.startContinuousMeasurement();
    flowReady = status == 0;
    if (!flowReady) {
        char message[64];
        errorToString(status, message, sizeof(message));
        Serial.println(message);
    }
}

void loop() {
    float flow;
    if (flowReady && sensor.readMeasurement(flow) == 0) {
        Serial.println(flow);
    }
    delay(20);
}
```
