/*__________________________________________________________________________________
|       Disciplina de Sistemas Embarcados - 2026-1
|       Prof. Douglas Renaux
| __________________________________________________________________________________
|
|		Lab 2
| __________________________________________________________________________________
*/

/**
 * @file     main.c
 * @author   André Augustin e Julia Torres
 * @brief    Solution to Lab 2 ELEW32 - UTFPR. \n 
 *           ...
 * @version  
 * @date     
 ******************************************************************************/

/*------------------------------------------------------------------------------
 *
 *      File includes
 *
 *------------------------------------------------------------------------------*/
#include <stdbool.h>
#include <stdint.h>
#include <stdarg.h>
#include "inc/hw_ints.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/debug.h"
#include "driverlib/fpu.h"
#include "driverlib/gpio.h"
#include "driverlib/interrupt.h"
#include "driverlib/pin_map.h"
#include "driverlib/rom.h"
#include "driverlib/rom_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/uart.h"
#include "drivers/buttons.h"
#include "utils/uartstdio.h"
#include "driverlib/timer.h"
#include "functions.h"

/*------------------------------------------------------------------------------
 *
 *      Typedefs and constants
 *
 *------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------
 *
 *      Global vars
 *
 *------------------------------------------------------------------------------*/

uint32_t g_ui32SysClock; //igual no WatchDog; contador de clocks
// volatile uint32_t timer = 0; // André: deixei comentado pq podemos utilizar as variáveis do functions.c, já que são globais
// volatile bool flag_start = 0; // André: leia o comentário de cima

/*------------------------------------------------------------------------------
 *
 *      File scope vars (static)
 *
 *------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------
 *
 *      Functions
 *
 *------------------------------------------------------------------------------*/
 //void SysTick_Handler(void);
 void funcaoJogo(void);
 
 void ConfigureUART(void)
 {
	 SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
	 SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
	 GPIOPinConfigure(GPIO_PA0_U0RX);
	 GPIOPinConfigure(GPIO_PA1_U0TX);
	 GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0);
	 GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_1);
	 UARTStdioConfig(0, 115200, g_ui32SysClock);
 }
 
 
/**
 * Main function.
 *
 * @returns int    - 
 */
int main( )
{
	
	//inicialização do clock:
	  g_ui32SysClock  = MAP_SysCtlClockFreqSet((SYSCTL_XTAL_25MHZ |
																							SYSCTL_OSC_MAIN |
                                             SYSCTL_USE_PLL |
                                             SYSCTL_CFG_VCO_240), 120000000);
	//configura o SysTick para basear o tempo em 1ms:
	MAP_SysTickPeriodSet(g_ui32SysClock/1000); 
	
	//inicialização do systick:
	ROM_SysTickEnable();
	ROM_SysTickIntEnable();
	
	//ENABLE dos periféricos (gpio e uart)
	SysCtlPeripheralEnable(SYSCTL_PERIPH_GPION); // leds d1´-d4: enable
	GPIOPinTypeGPIOOutput(GPIO_PORTN_BASE, GPIO_PIN_0);
	GPIOPinTypeGPIOOutput(GPIO_PORTN_BASE, GPIO_PIN_1);

	//ENABLE dos botões
	ButtonsInit();
	
	// Configura o gatilho da interrupção do botão SW1 para a borda de descida
	GPIOIntTypeSet(GPIO_PORTJ_BASE, GPIO_PIN_0, GPIO_FALLING_EDGE);
	
	// Habilitar a interrupção especificamente para o Pino 0 da Porta J
	GPIOIntEnable(GPIO_PORTJ_BASE, GPIO_PIN_0);
	
	// Habilita a interrupção da Porta J no controlador princiapl (NVIC) do processador
	IntEnable(INT_GPIOJ);
	
	//ENABLE e configuração UART
	ConfigureUART();
	
	//habilita interrupções:
	IntMasterEnable();
	
	while(1)
	{
		// Apaga o led1 e espera um tempo
		GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_0, 0);

		// Dar um atraso de 2 a 3 segundos:
		SysCtlDelay(g_ui32SysClock);
		
		// Limpa a memória do hardware
		GPIOIntClear(GPIO_PORTJ_BASE, GPIO_PIN_0);
		start = false;
		
		// Zera o cronometro
		relogio = 0;
		// Acende o led:
		GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_0, GPIO_PIN_0); 
		
		// Aqui ficamos esperando até a interrupção mudar o valor da flag
		while(!start && relogio < 3000)
		{} // Só fique esperando
		
		if(relogio >= 3000)
			UARTprintf("Tempo esgotado!\n\n");
		else
		{
			uint32_t ciclos_clock = relogio * 120000;
			UARTprintf("Tempo de reacao: %d ms | Clicos de clock: %u\n\n", relogio, ciclos_clock);
		}
			
		
		// start = false;
			
			// Pro resultado ter um tempo na tela:
		SysCtlDelay(g_ui32SysClock/3);
		
	}
    return 0;
}


