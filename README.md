# Sensirion SFM3000 and SFM3300-D Arduino Library

<table>
  <tr>
    <td><img src="assets/SFM3300D.png" alt="SFM flow sensor" width="240"><img src="assets/SFM3000.png" alt="SFM flow sensor" width="240"></td>
    <td>This Arduino library reads signed, temperature-compensated flow from the Sensirion SFM3000 and SFM3300-D over I²C. Both drivers provide CRC-checked raw and scaled readings, factory identification and calibration readback, and soft reset.</td>
  </tr>
</table>


| Model | Header | Driver class | Default address | Factory air scale | Factory air offset |
| --- | --- | --- | --- | --- | --- |
| [SFM3000](https://sensirion.com/products/catalog/SFM3000-200) | `SensirionI2CSfm3000.h` | `SensirionI2CSfm3000` | `0x40` | 140 counts/slm | 32000 counts |
| [SFM3300-D](https://sensirion.com/products/catalog/SFM3300-D) | `SensirionI2CSfm3300D.h` | `SensirionI2CSfm3300D` | `0x40` | 120 counts/slm | 32768 counts |

## Documentation

[API reference](API.md)

## Installation and wiring

1. Clone this repository into your Arduino sketchbook's `libraries` directory, or download the repository as a ZIP and use **Sketch → Include Library → Add .ZIP Library**. Install [Sensirion Core](https://github.com/Sensirion/arduino-core) as well.
2. Connect the sensor's VDD to 5 V and GND to the controller's ground. Connect SDA and SCL using the pinout for your sensor or evaluation board. Use I²C pull-ups compatible with the controller's I/O voltage and a level shifter when required.
3. Initialize `Wire` at a bus speed suitable for all connected devices, up to 400 kHz for these sensors. Both models ship with address `0x40`. Use separate buses or an I²C multiplexer if connecting two sensors with that address. [Sensirion I²C functional description](https://sensirion.com/media/documents/BE7405C4/6AC34DFB/GF_AN_SFM-05_I2C_Functional_Description.pdf)

## SFM3000 support

Use `SensirionI2CSfm3000` with the two-argument `begin(Wire, address)`, then call `startContinuousMeasurement()`. The application allows up to 100 ms after power is stable before sending the first command. The example reads the serial number before starting flow, so the driver runs its warm-up and discard sequence before returning the first sample.

```cpp
#include <SensirionI2CSfm3000.h>

SensirionI2CSfm3000 sensor;

// After Wire.begin() and sensor power-up:
sensor.begin(Wire, SFM300_I2C_ADDRESS_0);
uint32_t serialNumber;
const uint16_t serialStatus = sensor.readSerialNumber(serialNumber);
const uint16_t startStatus = sensor.startContinuousMeasurement();

// In the sampling loop:
float flowSlm;
if (startStatus == 0 && sensor.readMeasurement(flowSlm, 140.0f, 32000.0f) == 0) {
    // Use the air flow in standard liters per minute.
}
```

Open **File → Examples → Sensirion I2C SFM3000 → exampleUsage**, upload it, and open USB Serial at 115200 baud. [SFM3000 example sketch](examples/exampleUsage/exampleUsage.ino) · [SFM3000 datasheet](https://sensirion.com/media/documents/BA2F2B48/616681DC/Sensirion_Mass_Flow_Meters_SFM3000_Datasheet.pdf#page=3)

## SFM3300-D support

Use `SensirionI2CSfm3300D` with the same two-argument `begin(Wire, address)` and `startContinuousMeasurement()` sequence. The driver allows time for power-up, then handles the warm-up and discarded read on the first start. For flow-only setup, `begin(Wire)` binds the default address and starts flow in one call.

```cpp
#include <SensirionI2CSfm3300D.h>

SensirionI2CSfm3300D sensor;

// After Wire.begin() and enabling sensor power:
sensor.begin(Wire, SFM300_I2C_ADDRESS_0);
uint32_t serialNumber;
const uint16_t serialStatus = sensor.readSerialNumber(serialNumber);
const uint16_t startStatus = sensor.startContinuousMeasurement();

// In the sampling loop:
float flowSlm;
if (startStatus == 0 && sensor.readMeasurement(flowSlm) == 0) {
    // Use the air flow in standard liters per minute.
}
```

To run the complete serial-number and flow example, copy it into an Arduino sketch, upload it, and open USB Serial at 115200 baud. [SFM3300-D example](API.md#sfm3300-d-example-with-serial-number) · [SFM3300-D datasheet](https://sensirion.com/media/documents/8ECF0D28/62D13110/Sensirion_Datasheet_SFM3300-AW_SFM3300-D.pdf#page=3)

## Shared driver behavior

Both models expose `readMeasurementRaw()` for CRC-checked counts and `readMeasurement(flow, scaleFactor, offset)` for an explicit calibration. The SFM3300-D also provides `readMeasurement(flow)` with its factory air constants. Allow at least 500 µs between read attempts and use the reading only when the return status is zero.

Read `readSerialNumber()`, `readArticleNumber()`, and `readFlowCalibration()` before sampling. The serial number is available when its own status is zero. After any metadata request or `softReset()`, call `startContinuousMeasurement()` again before reading flow. [Method signatures, timing, and errors](API.md)

# Contributing

**Contributions are welcome!**

We develop and test this driver using our company internal tools (version
control, continuous integration, code review etc.) and automatically
synchronize the master branch with GitHub. But this doesn't mean t
hat we don't
respond to issues or don't accept pull requests on GitHub. In fact, you're very
welcome to open issues or create pull requests :)

Format the driver source and Arduino examples with clang-format 18 and the
repository configuration. [Sensirion Arduino Core style](https://github.com/Sensirion/arduino-core/blob/main/.clang-format)

```bash
clang-format -i src/*.cpp src/*.h examples/*/*.ino
clang-format --dry-run --Werror src/*.cpp src/*.h examples/*/*.ino
```

# License

See [LICENSE](LICENSE).
