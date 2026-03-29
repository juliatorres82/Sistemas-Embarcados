/*__________________________________________________________________________________
|       Disciplina de Sistemas Embarcados - 2023-2
|       Prof. Douglas Renaux
| __________________________________________________________________________________
|
|		Lab x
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
volatile uint32_t timer = 0;
volatile uint32_t user_timer = 0;
volatile bool botao_pressionado = 0;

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
 void funcaoJogo(void);
 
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
	//GPIOPinTypeGPIOOutput(GPIO_PORTN_BASE, GPIO_PIN_0);
	GPIOPinTypeGPIOOutput(GPIO_PORTN_BASE, GPIO_PIN_1);
	
	//enable sw2:
	MAP_SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOJ);
	while(!MAP_SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOJ));

	// configurar pino J como sendo de ENTRADA
	MAP_GPIOPinTypeGPIOInput(GPIO_PORTJ_BASE, GPIO_PIN_1);
	MAP_GPIOPadConfigSet(GPIO_PORTJ_BASE, GPIO_PIN_1, GPIO_STRENGTH_8MA, GPIO_PIN_TYPE_STD_WPU);

	//setando o tipo de desparo do pressionamento do botão : borda de descida
	MAP_GPIOIntTypeSet(GPIO_PORTJ_BASE, GPIO_PIN_1, GPIO_FALLING_EDGE);

	//habilitando interrupções na porta j e no controlador de interrupções (NVIC)
	MAP_GPIOIntEnable(GPIO_PORTJ_BASE, GPIO_INT_PIN_0 | GPIO_INT_PIN_1);
	MAP_IntEnable(INT_GPIOJ);

	//ENABLE dos botões
//	ButtonsInit();
	
	//ENABLE e configuração UART
	ConfigureUART();
	
	//habilita interrupções:
	IntMasterEnable();
	
	
	while(1){
		
		Jogo();
	}
    return 0;
}
