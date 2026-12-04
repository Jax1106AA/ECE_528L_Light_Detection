/**
 * @file main.c
 *
 * @brief Main source code for the Light_Detection (I2C) program.
 *
 * This file contains the main entry point for the Light_Detection (I2C) program.
 *
 * It establishes communication with the following peripheral using I2C to demonstrate light detection:
 *  - OPT3001 Ambient Light Sensor (TI BP-BASSENSORSMKII BoosterPack)
 *
 * The following Timer_A modules are used in this lab:
 *  - Timer_A0: Used to generate PWM signals that will be used to drive the DC motors
 *  - Timer_A1: Used to generate periodic interrupts at a specified rate (1 kHz)
 *
 * @author Aolany Acosta and Hernan Zapien Robles
**/

#include <stdint.h>
#include <math.h>
#include "msp.h"

#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/Timer_A1_Interrupt.h"
#include "inc/OPT3001.h"

// Enable printf output for debugging
#define DEBUG_ACTIVE 1

// Initial light threshold; adjust after testing
// Stop the motors below this light level
#define MIN_LUX_THRESHOLD 100.0

// Temporary value—replace with the maximum lux measured during hardware testing
#define MAX_MEASURED_LUX 10000.0

// Motor duty-cycle limits: 20% minimum and 70% maximum
#define MIN_MOTOR_DUTY_CYCLE 3000
#define MAX_MOTOR_DUTY_CYCLE 10500
// Structure used to store the light-sensor result
OPT3001_Result Light;

// Calculated light intensity in lux
static double lux = 0;


// Initial left-motor duty cycle: 25%
static uint16_t Duty_Cycle_Left = 3750;

// Initial right-motor duty cycle: 25%
static uint16_t Duty_Cycle_Right = 3750;

// Function prototypes
void Sample_Light_Sensor(void);
void Controller_1(void);
void Timer_A1_Periodic_Task(void);

int main(void)
{
    // Initialize the 48 MHz clock
    Clock_Init48MHz();

    // Disable interrupts during initialization
    DisableInterrupts();

    // Initialize the built-in LEDs
    LED1_Init();
    LED2_Init();

    // Initialize the chassis LEDs
    Chassis_Board_LEDs_Init();

    // Initialize UART for printf
    EUSCI_A0_UART_Init_Printf();

    // Initialize Timer A1 with a 1 kHz interrupt rate
    Timer_A1_Interrupt_Init(
        &Timer_A1_Periodic_Task,
        TIMER_A1_INT_CCR0_VALUE
    );

    // Initialize the DC motors
    Motor_Init();

    // Initialize the I2C module
    EUSCI_B1_I2C_Init();

    // Set P8.0 high to mark the start of OPT3001 initialization
    P8->OUT |= 0x01;

    // Initialize the OPT3001 light sensor
    OPT3001_Init();

    // Set P8.0 low to mark the end of OPT3001 initialization
    P8->OUT &= ~0x01;

    // Enable Timer A1 and other interrupts
    EnableInterrupts();

    while (1)
    {
        Sample_Light_Sensor();

    #ifdef DEBUG_ACTIVE
        printf("\nLight Sensor Exponent: %d\n", Light.Exponent);
        printf("Light Sensor Mantissa: %d\n", Light.Result);
        printf("Light Sensor Lux: %f\n\n", lux);

        Clock_Delay1ms(100);
    #endif
    }
}

/**
 * @brief Controls the robot motors according to the measured light intensity.
 *
 * Stops the motors when the measured lux is at or below the minimum
 * threshold. Above that threshold, the measured lux is linearly mapped
 * to a motor duty cycle between 20% and 70%. Values at or above the
 * measured maximum lux are limited to a 70% duty cycle.
 *
 * @param None
 *
 * @return None
 */

void Controller_1(void)
{
    double normalized_lux;
    uint16_t motor_duty_cycle;

    // Stop the robot when the measured light is too low
    if (lux <= MIN_LUX_THRESHOLD)
    {
        Duty_Cycle_Left = 0;
        Duty_Cycle_Right = 0;
        Motor_Stop();
        return;
    }

    // Convert the measured lux into a value between 0.0 and 1.0
    normalized_lux =
        (lux - MIN_LUX_THRESHOLD) /
        (MAX_MEASURED_LUX - MIN_LUX_THRESHOLD);

    // Prevent readings above the measured maximum from exceeding 70%
    if (normalized_lux > 1.0)
    {
        normalized_lux = 1.0;
    }

    // Map the normalized light level from 20% to 70% duty cycle
    motor_duty_cycle =
        MIN_MOTOR_DUTY_CYCLE +
        (uint16_t)(normalized_lux *
        (MAX_MOTOR_DUTY_CYCLE - MIN_MOTOR_DUTY_CYCLE));

    Duty_Cycle_Left = motor_duty_cycle;
    Duty_Cycle_Right = motor_duty_cycle;

    Motor_Forward(Duty_Cycle_Left, Duty_Cycle_Right);
}

/**
 * @brief Executes the light-based motor controller from Timer A1.
 *
 * This function is called periodically by the Timer A1 interrupt and
 * updates the robot’s motion using the latest calculated lux value.
 *
 * @param None
 *
 * @return None
 */

void Timer_A1_Periodic_Task(void)
{
    Controller_1();
}

/**
 * @brief Samples the OPT3001 sensor and calculates light intensity.
 *
 * Reads the OPT3001 result register and converts its exponent and
 * mantissa fields into a light measurement expressed in lux.
 *
 * @param None
 *
 * @return None
 */
void Sample_Light_Sensor(void)
{
    Light = OPT3001_Read_Light();

    lux = 0.01 * pow(2, Light.Exponent) * Light.Result;
}




