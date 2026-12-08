# Sensirion I2C SFM3000 Arduino Library

This is the Sensirion SFM3000 library for Arduino using the
modules I2C interface.


# Installation

To install, download the latest release as .zip file and add it to your
[Arduino IDE](http://www.arduino.cc/en/main/software) via

	Sketch => Include Library => Add .ZIP Library...

Don't forget to **install the dependencies** listed below the same way via `Add
.ZIP Library`

Note: Installation via the Arduino Library Manager is coming soon.

# Dependencies

* [Sensirion Core](https://github.com/Sensirion/arduino-core) Version 0.6.0


# Quick Start

1. Connect the SFM3000 Sensor to your Arduino board's standard
   I2C bus. Check the pinout of your Arduino board to find the correct pins.
   The pinout of the SFM3000 Sensor board can be found in the
   data sheet.

    * **VDD** of the SEK-SFM to the **5V** of your Arduino board
    * **GND** of the SEK-SFM to the **GND** of your Arduino board
    * **SCL** of the SEK-SFM to the **SCL** of your Arduino board
    * **SDA** of the SEK-SFM to the **SDA** of your Arduino board

2. Open the `exampleUsage` sample project within the Arduino IDE

   	File => Examples => Sensirion I2C SFM3000 => exampleUsage

3. Click the `Upload` button in the Arduino IDE or

   	Sketch => Upload

4. When the upload process has finished, open the `Serial Monitor` or `Serial
   Plotter` via the `Tools` menu to observe the measurement values. Note that
   the `Baud Rate` in the corresponding window has to be set to `115200 baud`.

# SFM3300-D support

This fork adds an SFM3300-D interface using the same Sensirion Core
dependency. Start the I²C bus at up to 400 kHz and enable the sensor's 5 V
supply before calling `begin`. Call `readMeasurement` only after
`begin` succeeds.

```cpp
#include <SensirionI2CSfm3300D.h>

SensirionI2CSfm3300D sensor;

// After Wire.begin() and sensor power-up:
uint16_t error = sensor.begin(Wire);

// In the sampling loop, at least 500 us between attempts:
float flow;
if (error == 0 && sensor.readMeasurement(flow) == 0) {
    // Use flow in standard liters per minute.
}
```

Startup waits for power-up, starts measurement, discards the first read
(which may be NACKed), and sends the start command again. Output uses the
SFM3300-D air calibration at address `0x40` and is updated only when the
full frame passes CRC. The caller controls the read cadence. If the
sensor stops responding, power-cycle it and call `begin` again.

See the [SFM3300-D datasheet](https://sensirion.com/media/documents/8ECF0D28/62D13110/Sensirion_Datasheet_SFM3300-AW_SFM3300-D.pdf)
and the [SFM3xxx I²C functional description](https://sensirion.com/media/documents/BE7405C4/62D13098/Sensirion_I2C_Functional_Description_SFM3xxx.pdf).

# Contributing

**Contributions are welcome!**

We develop and test this driver using our company internal tools (version
control, continuous integration, code review etc.) and automatically
synchronize the master branch with GitHub. But this doesn't mean that we don't
respond to issues or don't accept pull requests on GitHub. In fact, you're very
welcome to open issues or create pull requests :)

This Sensirion library uses
[`clang-format`](https://releases.llvm.org/download.html) to standardize the
formatting of all our `.cpp` and `.h` files. Make sure your contributions are
formatted accordingly:

The `-i` flag will apply the format changes to the files listed.

```bash
clang-format -i src/*.cpp src/*.h
```

Note that differences from this formatting will result in a failed build until
they are fixed.

# License

See [LICENSE](LICENSE).
