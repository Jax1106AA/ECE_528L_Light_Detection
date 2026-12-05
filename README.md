# ECE 528/L - Lab 5: Light Detection

**California State University, Northridge**  
**Department of Electrical and Computer Engineering**  
**Authors:** Aolany Acosta and Hernan Zapien Robles

## Overview

This project uses the MSP432P401R microcontroller and the OPT3001 ambient light sensor on the TI BP-BASSENSORSMKII BoosterPack. The MSP432 communicates with the sensor through I2C using the EUSCI_B1 module.

The measured light intensity is converted into lux and used to control the speed of the TI-RSLK MAX robot. Motor speed gradually increases as the measured light intensity increases, and the maximum motor duty cycle is limited to 70%.

## Required Hardware

- TI MSP432P401R LaunchPad
- TI-RSLK MAX chassis
- TI BP-BASSENSORSMKII BoosterPack
- OPT3001 ambient light sensor
- Pololu gearmotors
- USB-A to Micro-USB cable
- Flashlight
- Oscilloscope and three probes
- Breadboard and jumper wires

## Pin Connections

| OPT3001 Signal | MSP432 Pin | Purpose |
|---|---|---|
| VDD | P4.5 | Sensor power |
| ADDR | GND | Selects I2C address `0x44` |
| GND | GND | Ground |
| SCL | P6.5 | I2C clock |
| INT | P4.2 | Sensor interrupt |
| SDA | P6.4 | I2C data |

## Pre-Lab Questions

### 1. What is lux, and how does the OPT3001 calculate it?

Lux is the SI unit of illuminance. One lux represents one lumen of visible light distributed over one square meter.

The OPT3001 result register contains a 4-bit exponent, `E`, and a 12-bit fractional result or mantissa, `R`. The measured light intensity is calculated using:

```text
lux = 0.01 x 2^E x R
```

Where:

- `E` is the 4-bit exponent from bits 15-12.
- `R` is the 12-bit fractional result from bits 11-0.
- `0.01 x 2^E` is the lux represented by each least significant bit.

### 2. Possible OPT3001 I2C addresses

The OPT3001 supports four 7-bit I2C addresses, selected by the ADDR connection:

| ADDR Connection | Binary Address | Hexadecimal Address |
|---|---:|---:|
| GND | `1000100` | `0x44` |
| VDD | `1000101` | `0x45` |
| SDA | `1000110` | `0x46` |
| SCL | `1000111` | `0x47` |

The BoosterPack connects ADDR to ground, so this project uses address `0x44`.

### 3. Structures in C

A `struct` is a user-defined C data type that groups related variables, possibly of different types, under one name. Structures can represent objects such as sensor results, configuration registers, coordinates, or student records.

```c
#include <stdio.h>

struct NumberPair
{
    int first;
    int second;
};

int main(void)
{
    struct NumberPair values = {10, 25};

    printf("First value: %d\n", values.first);
    printf("Second value: %d\n", values.second);

    return 0;
}
```

## Software Implementation

The completed software includes:

- EUSCI_B1 initialization for 400 kHz I2C communication
- Single-byte and multiple-byte I2C transmit functions
- Single-byte and multiple-byte I2C receive functions
- OPT3001 register reading and writing
- Continuous automatic-range light measurements
- Conversion of the OPT3001 exponent and mantissa into lux
- UART output for viewing sensor measurements
- Timer A1 periodic motor-control updates
- Gradual light-based DC motor speed control
- A maximum motor duty-cycle limit of 70%

## Motor-Control Algorithm

The controller compares the measured lux with a minimum-light threshold. At or below the threshold, the motors stop. Above the threshold, the lux measurement is normalized and linearly mapped to a duty cycle between 20% and 70%.

```text
normalized_lux =
(lux - minimum_lux) / (maximum_lux - minimum_lux)

duty_cycle =
minimum_duty + normalized_lux x (maximum_duty - minimum_duty)
```

The calibrated values are:

- Minimum light threshold: `500 lux`
- Maximum valid OPT3001 measurement: `83,865.60 lux`
- Minimum running duty cycle: `3,000`, or 20%
- Maximum duty cycle: `10,500`, or 70%

Readings above the valid OPT3001 range are treated as sensor saturation and do not increase the motor duty cycle above 70%.

## Results and Screenshots

### OPT3001 Serial-Terminal Output

The terminal displayed the OPT3001 exponent, mantissa, and calculated lux measurements.

![OPT3001 terminal output](Screenshots/ece528L_lab5_light_sensor_terminal_output.png)

### I2C Address Verification

The oscilloscope was used to observe the I2C transaction and verify the OPT3001 address.

![OPT3001 I2C address](Screenshots/ece528L_opt3001_i2c_address.png)

### I2C Clock Frequency

The SCL waveform was measured using the oscilloscope.

![I2C clock frequency](Screenshots/ece528L_i2c_clk_freq.png)

### Debug Signal

The P8.0 debug signal indicated the beginning and end of OPT3001 initialization.

![OPT3001 debug signal](Screenshots/ece528L_lab5_debug_signal.png)

## Post-Lab Questions

### 1. What happens if the I2C pull-up resistances are significantly increased?

The SDA and SCL lines form RC circuits with the bus capacitance. Increasing the pull-up resistance increases the RC time constant and produces slower, more rounded rising edges. If the resistance is too large, the signals may not reach a valid logic-high voltage before the next transition, causing timing violations and communication errors.

### 2. How can multiple devices use the same I2C bus?

Multiple peripheral devices can share the same SDA and SCL lines because each device has a unique I2C address. The controller generates a START condition and transmits the intended peripheral address with a read/write bit. Only the device matching the address acknowledges and participates in the transaction.

### 3. Advantages and disadvantages of I2C

Advantages:

- Only two signal wires are required.
- Multiple peripherals can share the same bus.
- Device addressing is built into the protocol.
- The protocol includes acknowledgment of transmitted data.

Disadvantages:

- Pull-up resistors are required.
- Speed and distance are limited by bus capacitance.
- Devices can have address conflicts.
- I2C is generally slower than SPI.
- A bus fault can interfere with every connected device.

### 4. Measured I2C clock frequency

The expected SCL frequency is:

```text
SCL = 12 MHz / 30 = 400 kHz
```

The measured value should be recorded from the oscilloscope screenshot and compared with the expected 400 kHz value.

## Author Contributions

- **Aolany Acosta:** Implemented and documented the I2C driver, OPT3001 driver, lux conversion, motor-control algorithm, repository organization, and README.
- **Hernan Zapien Robles:** Assisted with code review, sensor and motor testing, hardware verification, threshold calibration, and oscilloscope measurements.
- Both partners contributed to reviewing the project and preparing the final submission.

## References

- ECE 528/L, *Lab 5: Light Detection*, California State University, Northridge, Fall 2026.
- Texas Instruments, *OPT3001 Ambient Light Sensor Datasheet*.
- Texas Instruments, *MSP432P4xx Microcontrollers Technical Reference Manual*.
- Texas Instruments, *BP-BASSENSORSMKII Sensor BoosterPack*.
