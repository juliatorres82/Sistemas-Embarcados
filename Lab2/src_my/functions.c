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
//variáveis globais que podem ser alteradas via interrupção
volatile uint32_t relogio = 0;
volatile bool start = 0;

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

void GPIOJ_Handler(void)
{
	//	Limpar a flag de interrupção
	GPIOIntClear(GPIO_PORTJ_BASE, GPIO_PIN_0);
	start = true; // Acionar a flag pra avisar que o botão foi pressionado
}
 
