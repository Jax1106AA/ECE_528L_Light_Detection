# ECE 528/L - Lab 5: Light Detection

**California State University, Northridge**  

**Department of Electrical and Computer Engineering**

**Authors:** Aolany Acosta and Hernan Zapien Robles

## Overview

This project uses the MSP432P401R microcontroller and the OPT3001 ambient light sensor on the TI BP-BASSENSORSMKII BoosterPack. The MSP432 communicates with the sensor through I2C using the EUSCI_B1 module.

The measured light intensity is converted into lux and used to control the speed of the TI-RSLK MAX robot. Motor speed gradually increases as the measured light intensity increases. The maximum motor duty cycle is limited to 70%.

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

The OPT3001 result register contains a 4-bit exponent, `E`, and a 12-bit fractional result or mantissa, `R`.

The measured light intensity is calculated using:

```text

lux = 0.01 × 2^E × R

