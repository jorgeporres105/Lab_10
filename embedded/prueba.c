#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/uart.h"

#define LED_PORT   GPIO_PORTN_BASE
#define LED_PIN    GPIO_PIN_0
#define MOTOR_PORT GPIO_PORTM_BASE
#define MOTOR_PIN  GPIO_PIN_0

int main(void) {
    uint32_t ui32SysClock = SysCtlClockFreqSet(
        (SYSCTL_XTAL_25MHZ | SYSCTL_OSC_MAIN | SYSCTL_USE_PLL | SYSCTL_CFG_VCO_240),
        120000000
    );

    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPION);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOM);

    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTConfigSetExpClk(
        UART0_BASE, ui32SysClock, 115200,
        (UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE)
    );

    GPIOPinTypeGPIOOutput(LED_PORT, LED_PIN);
    GPIOPinTypeGPIOOutput(MOTOR_PORT, MOTOR_PIN);

    while (1) {
        if (UARTCharsAvail(UART0_BASE)) {
            char c = UARTCharGet(UART0_BASE);
            if (c >= '0' && c <= '9') {
                int d = c - '0';
                if (d % 2 == 0) {
                    GPIOPinWrite(LED_PORT, LED_PIN, LED_PIN);
                    GPIOPinWrite(MOTOR_PORT, MOTOR_PIN, MOTOR_PIN);
                } else {
                    GPIOPinWrite(LED_PORT, LED_PIN, 0);
                    GPIOPinWrite(MOTOR_PORT, MOTOR_PIN, 0);
                }
            }
        }
    }
}
