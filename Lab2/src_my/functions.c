/*__________________________________________________________________________________
|       Disciplina de Sistemas Embarcados - 2026-1
|       Prof. Douglas Renaux
| __________________________________________________________________________________
|
|		Lab 2
| __________________________________________________________________________________
*/

/**
<<<<<<< Updated upstream
 * @file     main.c
 * @author   André Augustin e Julia Torres
=======
 * @file     functions.c
 * @author   Andrï¿½ Augustin e Julia Torres
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream
//variáveis globais que podem ser alteradas via interrupção
volatile uint32_t relogio = 0;
volatile bool start = 0;

=======
//variï¿½veis globais que podem ser alteradas via interrupï¿½ï¿½o
extern uint32_t g_ui32SysClock;
extern uint32_t timer;
extern uint32_t user_timer;
extern bool botao_pressionado;
>>>>>>> Stashed changes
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
void SysTick_Handler(void)
{
	// A cada 1 milissegundo o processador pula pra cá, soma 1 e volta
	relogio++;
}

<<<<<<< Updated upstream
void GPIOJ_Handler(void)
{
	//	Limpar a flag de interrupção
	GPIOIntClear(GPIO_PORTJ_BASE, GPIO_PIN_0);
	start = true; // Acionar a flag pra avisar que o botão foi pressionado
=======
//HANDLER SW2:
void GPIOJ_Handler(void){ //Mesmo nome da funï¿½ï¿½o de interrupï¿½ï¿½o do arquivo de system-TM4C129.c 
	//mapeia qual pino causou a interrupï¿½ï¿½o:
	uint32_t pin =  MAP_GPIOIntStatus(GPIO_PORTJ_BASE, true);
	
	//ack (limpa interrupï¿½ï¿½o):
	MAP_GPIOIntClear(GPIO_PORTJ_BASE, pin);
	
	if(pin & GPIO_PIN_1){
		botao_pressionado = true;
		user_timer = timer;
		UARTprintf(" tempo de resposta: %d ms\n", timer);
		apagaLeds();
	}
}

void apagaLeds(){
		//GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_0, 0);
		GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_1, 0);
>>>>>>> Stashed changes
}
 
