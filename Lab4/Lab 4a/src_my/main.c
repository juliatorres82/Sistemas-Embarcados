#include <stdbool.h>
#include <stdint.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/rom.h"
#include "driverlib/rom_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/uart.h"
#include "driverlib/adc.h"
#include "utils/uartstdio.h"
#include "driverlib/interrupt.h"
#include "driverlib/systick.h"

uint32_t g_ui32SysClock;
volatile bool flag_200ms = false; 

void SysTick_Handler(void) {
    flag_200ms = true;
}

void ConfigureUART(void) {
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTStdioConfig(0, 115200, g_ui32SysClock);
}

void ConfigureJoystick(void) {
   
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE); 
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC); 
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);  

    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {}
		while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOC)) {}
		
    // SEL: PC6 (J1.5)
    GPIOPinTypeGPIOInput(GPIO_PORTC_BASE, GPIO_PIN_6);
    GPIOPadConfigSet(GPIO_PORTC_BASE, GPIO_PIN_6, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

    // eixos X (PE4) e Y (PE3)
    GPIOPinTypeADC(GPIO_PORTE_BASE, GPIO_PIN_4 | GPIO_PIN_3); 

    ADCSequenceDisable(ADC0_BASE, 1);
    ADCSequenceConfigure(ADC0_BASE, 1, ADC_TRIGGER_PROCESSOR, 0);

    // canal 9 =  PE4 (X), canal 0 = PE3 (Y)
    ADCSequenceStepConfigure(ADC0_BASE, 1, 0, ADC_CTL_CH9);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 1, ADC_CTL_CH0 | ADC_CTL_IE | ADC_CTL_END);

    ADCSequenceEnable(ADC0_BASE, 1);
    ADCIntClear(ADC0_BASE, 1);
}

void ConfigureLED_RGB(void) {
    // habilta porta F (vermelho e verde) e porta G (azul)
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF); 
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOG); 
    
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOG)) {}
    
    // configura PF2, PF3 e PG0 como saidas
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_2 | GPIO_PIN_3);
    GPIOPinTypeGPIOOutput(GPIO_PORTG_BASE, GPIO_PIN_0);
    
    // inicia com todos os LEDs apagados
    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2 | GPIO_PIN_3, 0);
    GPIOPinWrite(GPIO_PORTG_BASE, GPIO_PIN_0, 0);
}

void ConfigureSysTick(void) {
    SysTickPeriodSet(g_ui32SysClock / 5); 
    SysTickIntEnable();
    SysTickEnable();
}

int main(void) {

    g_ui32SysClock = MAP_SysCtlClockFreqSet((SYSCTL_XTAL_25MHZ | SYSCTL_OSC_MAIN | 
                                            SYSCTL_USE_PLL | SYSCTL_CFG_VCO_240), 120000000);

    ConfigureUART();
    ConfigureJoystick();
    ConfigureLED_RGB();
    ConfigureSysTick();
    
    IntMasterEnable(); 

    UARTprintf("\n--- Lab Sistemas Embarcados: Joystick Iniciado ---\n");

    while(1) {
        if(flag_200ms) {
            flag_200ms = false; 

            uint32_t adc_valores[2];
            uint32_t botao;

            //le o adc
            ADCProcessorTrigger(ADC0_BASE, 1);
            while(!ADCIntStatus(ADC0_BASE, 1, false)) {}
            ADCIntClear(ADC0_BASE, 1);
            ADCSequenceDataGet(ADC0_BASE, 1, adc_valores);
            
            uint32_t eixo_X = adc_valores[0];
            uint32_t eixo_Y = adc_valores[1];
            botao = GPIOPinRead(GPIO_PORTC_BASE, GPIO_PIN_6);

            UARTprintf("X: %4d | Y: %4d | Botao: %s\n",  eixo_X, eixo_Y, (botao == 0) ? "PRESSIONADO" : "SOLTO");

            // leds (PF2, PF3, PG0)
            uint8_t valF = 0; // controla PF2 (vermelho) e PF3 (verde)
            uint8_t valG = 0; // contorle PG0 (azul)

            if (botao == 0) {
                // liga tudo (branco)
                valF = GPIO_PIN_2 | GPIO_PIN_3; 
                valG = GPIO_PIN_0;
            } 
            else {
                // se o botao NAO estiver pressionado: 
                if (eixo_X > 3000) {
                    valF = GPIO_PIN_2; // vermelho (PF2)
                } 
                else if (eixo_X < 1000) {
                    valF = GPIO_PIN_3; // verde (PF3)
                } 
                else if (eixo_Y > 3000) {
                    valG = GPIO_PIN_0; // azul (PG0)
                } 
                else if (eixo_Y < 1000) {
                    valF = GPIO_PIN_2; // roxo (vermelho + azul)
                    valG = GPIO_PIN_0; 
                }
            }

            GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2 | GPIO_PIN_3, valF);
            GPIOPinWrite(GPIO_PORTG_BASE, GPIO_PIN_0, valG);
        }
    }
}