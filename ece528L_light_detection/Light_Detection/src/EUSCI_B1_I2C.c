/**
 * @file EUSCI_B1_I2C.c
 * @brief Source code for the EUSCI_B1_I2C driver.
 *
 * This file contains the function definitions for the EUSCI_B1_I2C driver.
 * The EUSCI_B1_I2C driver uses busy-wait implementation.
 *
 * @note This function assumes that the necessary pin configurations for I2C communication have been performed
 *       on the corresponding pins. The output from the pins will be observed using an oscilloscope.
 *       - P6.4 (SDA)
 *       - P6.5 (SCL)
 *
 * For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author
 *
 */

#include "../inc/EUSCI_B1_I2C.h"

void EUSCI_B1_I2C_Init()
{
    // Hold the EUSCI_B1 module in reset mode
    EUSCI_B1->CTLW0 |= 0x0001;

    // Configure 7-bit addressing
    EUSCI_B1->CTLW0 &= ~0xC000;

    // Configure as a single-master device
    EUSCI_B1->CTLW0 &= ~0x2000;

    // Configure the module as an I2C master
    EUSCI_B1->CTLW0 |= 0x0800;

    // Select I2C mode
    EUSCI_B1->CTLW0 |= 0x0600;

    // Enable synchronous mode
    EUSCI_B1->CTLW0 |= 0x0100;

    // Select SMCLK as the clock source
    EUSCI_B1->CTLW0 |= 0x00C0;

    // Clear the transmit ACK bit
    EUSCI_B1->CTLW0 &= ~0x0020;

    // Configure master-receiver mode
    EUSCI_B1->CTLW0 &= ~0x0010;

    // Clear the transmit NACK bit
    EUSCI_B1->CTLW0 &= ~0x0008;

    // Clear the STOP-condition bit
    EUSCI_B1->CTLW0 &= ~0x0004;

    // Clear the START-condition bit
    EUSCI_B1->CTLW0 &= ~0x0002;

    // Disable advanced I2C features
    EUSCI_B1->CTLW1 &= ~0x01FF;

    // Divide 12 MHz SMCLK by 30 to produce a 400 kHz I2C clock
    EUSCI_B1->BRW = 30;

    // Configure P6.4 as SDA and P6.5 as SCL
    P6->SEL0 |= 0x30;
    P6->SEL1 &= ~0x30;

    // Disable all I2C interrupts
    EUSCI_B1->IE &= ~0x7FFF;

    // Release the EUSCI_B1 module from reset mode
    EUSCI_B1->CTLW0 &= ~0x0001;
}

void EUSCI_B1_I2C_Send_A_Byte(uint8_t slave_address, uint8_t data)
{
    // Wait until the EUSCI_B1 module is no longer busy
    while ((EUSCI_B1->STATW & 0x0010) != 0);

    // Set the I2C peripheral device address
    EUSCI_B1->I2CSA = slave_address;

    // Select transmitter mode, clear STOP, and generate START
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0004) | 0x0012;

    // Wait until the transmit buffer is ready
    while ((EUSCI_B1->IFG & 0x0002) == 0);

    // Place the data in the transmit buffer
    EUSCI_B1->TXBUF = data;

    // Wait until the data has been transmitted
    while ((EUSCI_B1->IFG & 0x0002) == 0);

    // Generate the STOP condition
    EUSCI_B1->CTLW0 |= 0x0004;

    // Clear the transmit interrupt flag
    EUSCI_B1->IFG &= ~0x0002;
}

void EUSCI_B1_I2C_Send_Multiple_Bytes(
    uint8_t slave_address,
    uint8_t *data_buffer,
    uint32_t packet_length)
{
    // Wait until the EUSCI_B1 module is no longer busy
    while ((EUSCI_B1->STATW & 0x0010) != 0);

    // Set the I2C peripheral device address
    EUSCI_B1->I2CSA = slave_address;

    // Select transmitter mode, clear STOP, and generate START
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0004) | 0x0012;

    // Transfer each byte from the data buffer
    for (int i = 0; i < packet_length; i++)
    {
        // Wait until the transmit buffer is ready
        while ((EUSCI_B1->IFG & 0x0002) == 0);

        // Place the next byte in the transmit buffer
        EUSCI_B1->TXBUF = data_buffer[i];
    }

    // Wait until the final byte has been transmitted
    while ((EUSCI_B1->IFG & 0x0002) == 0);

    // Generate the STOP condition
    EUSCI_B1->CTLW0 |= 0x0004;

    // Clear the transmit interrupt flag
    EUSCI_B1->IFG &= ~0x0002;
}

uint8_t EUSCI_B1_I2C_Receive_A_Byte(uint8_t slave_address)
{
    // Wait until the EUSCI_B1 module is no longer busy
    while ((EUSCI_B1->STATW & 0x0010) != 0);

    // Hold the EUSCI_B1 module in reset mode
    EUSCI_B1->CTLW0 |= 0x0001;

    // Set the byte-counter threshold to one byte
    EUSCI_B1->TBCNT |= 0x0001;

    // Release the EUSCI_B1 module from reset mode
    EUSCI_B1->CTLW0 &= ~0x0001;

    // Set the I2C peripheral device address
    EUSCI_B1->I2CSA = slave_address;

    // Select receiver mode and generate START and STOP conditions
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0010) | 0x0006;

    // Wait until data has been received
    while ((EUSCI_B1->IFG & 0x0001) == 0);

    // Return the byte from the receive buffer
    return ((uint8_t)(EUSCI_B1->RXBUF));
}

void EUSCI_B1_I2C_Receive_Multiple_Bytes(
    uint8_t slave_address,
    uint8_t *data_buffer,
    uint16_t packet_length)
{
    // Set the I2C peripheral device address
    EUSCI_B1->I2CSA = slave_address;

    // Select receiver mode and generate the START condition
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0010) | 0x0002;

    // Read each byte and place it in the data buffer
    for (int i = 0; i < packet_length; i++)
    {
        // Generate STOP before receiving the final byte
        if (i == (packet_length - 1))
        {
            EUSCI_B1->CTLW0 |= 0x0004;
        }

        // Wait until a byte has been received
        while ((EUSCI_B1->IFG & 0x0001) == 0);

        // Copy the received byte into the data buffer
        data_buffer[i] = EUSCI_B1->RXBUF;
    }

    // Wait until the STOP condition has finished
    while ((EUSCI_B1->CTLW0 & 0x0004) != 0);
}
