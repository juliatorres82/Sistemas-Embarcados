#include <stdbool.h>
#include <stdint.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_nvic.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/uart.h"
#include "driverlib/systick.h"
#include "utils/uartstdio.h"

extern void GeraPulsos_Assembly(void);

uint32_t g_ui32SysClock;

// *****************************************************************************************************
// tecnica 1: C + tivaware (seguro, mas lento)

void GeraPulsos_TivaWare(void) {
    for (int i = 0; i < 1000; i++) {
        GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_1, GPIO_PIN_1); // HIGH
        GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_1, 0);          // LOW
    }
}
// *****************************************************************************************************



// *****************************************************************************************************
// tecnica 2: C direto nos registradores (bare metal)
void GeraPulsos_C_Direto(void) {
    // endereço exato do registrador de dados mascarado apenas para o pino 1 == LDR em assembly
    volatile uint32_t *pino_LED1 = (volatile uint32_t *)(GPIO_PORTN_BASE + (GPIO_PIN_1 << 2));
    
    for (int i = 0; i < 1000; i++) {
        *pino_LED1 = GPIO_PIN_1; // HIGH
        *pino_LED1 = 0;          // LOW
    }
}
// *****************************************************************************************************



// *****************************************************************************************************
// benchmark (medicao do tempo)

void MedirExecucao(const char* nome_tecnica, void (*funcao_teste)(void)) {
    uint32_t tempo_inicial, tempo_final, ciclos_totais;

    // Reseta o SysTick para o valor máximo (24 bits)
    HWREG(NVIC_ST_CURRENT) = 0;
    
    // Captura o tempo antes da função rodar
    tempo_inicial = SysTickValueGet();
    
    funcao_teste();
    tempo_final = SysTickValueGet();
    ciclos_totais = tempo_inicial - tempo_final;

    // Converte os ciclos de clock para microsegundos (Clock de 120MHz)
    // 120 ciclos = 1 microsegundo
    uint32_t tempo_us = ciclos_totais / (g_ui32SysClock / 1000000);

    // Imprime os resultados
    UARTprintf("[%s]\n", nome_tecnica);
    UARTprintf("Ciclos de Clock: %u\n", ciclos_totais);
    UARTprintf("Tempo Total: %u us\n", tempo_us);
    UARTprintf("---------------------------------------\n");
}
// *****************************************************************************************************


// =========================================================================
// CONFIGURAÇÕES GERAIS
// =========================================================================

void ConfigureUART(void) {
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTStdioConfig(0, 115200, g_ui32SysClock);
}

void ConfigureHardware(void) {
    g_ui32SysClock = SysCtlClockFreqSet((SYSCTL_XTAL_25MHZ | SYSCTL_OSC_MAIN | 
                                         SYSCTL_USE_PLL | SYSCTL_CFG_VCO_240), 120000000);

		ConfigureUART();
	
	// configura o led 1 (pn1)
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPION);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPION)) {}
    GPIOPinTypeGPIOOutput(GPIO_PORTN_BASE, GPIO_PIN_1);
    GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_1, 0); // Começa apagado

    // Configura o SysTick (Será usado como cronômetro, sem interrupção)
    SysTickPeriodSet(0x00FFFFFF); // Valor máximo do contador
    SysTickEnable();
}

int main(void) {
    ConfigureHardware();

    UARTprintf("\n\nINICIANDO BENCHMARK DOS 1000 PULSOS...\n\n");

    // Roda os testes
    MedirExecucao("Tecnica: C + TivaWare", GeraPulsos_TivaWare);
    SysCtlDelay(g_ui32SysClock / 3); // Pequeno atraso entre os testes

    MedirExecucao("Tecnica: C (Acesso Direto)", GeraPulsos_C_Direto);
    SysCtlDelay(g_ui32SysClock / 3);

    MedirExecucao("Tecnica: Assembly", GeraPulsos_Assembly);

    UARTprintf("Testes concluidos.\n");

    while(1) {
        // Nada mais a fazer, fica em loop infinito.
    }
}