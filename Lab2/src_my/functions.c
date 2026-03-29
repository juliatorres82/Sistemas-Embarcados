/*__________________________________________________________________________________
|       Disciplina de Sistemas Embarcados - 2023-2
|       Prof. Douglas Renaux
| __________________________________________________________________________________
|
|		Lab 2
| __________________________________________________________________________________
*/

/**
 * @file     functions.c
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
//variáveis globais que podem ser alteradas via interrupção
extern uint32_t g_ui32SysClock;
extern uint32_t timer;
extern uint32_t user_timer;
extern bool botao_pressionado;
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
  void ConfigureUART(void){
	 SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
	 SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
	 GPIOPinConfigure(GPIO_PA0_U0RX);
	 GPIOPinConfigure(GPIO_PA1_U0TX);
	 GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0);
	 GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_1);
	 UARTStdioConfig(0, 115200, g_ui32SysClock);
 }
	
void SysTick_Handler(void){
		timer++; //em ms
}

//HANDLER SW2:
void GPIOJ_Handler(void){ //Mesmo nome da função de interrupção do arquivo de system-TM4C129.c 
	//mapeia qual pino causou a interrupção:
	uint32_t pin =  MAP_GPIOIntStatus(GPIO_PORTJ_BASE, true);
	
	//ack (limpa interrupção):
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
}
 
void Jogo(void) {
	
	if(timer == 0) 
		UARTprintf("Jogo iniciado!! \n");

	if(botao_pressionado) return;
	
	if(timer <= 1000){
		//acende leds
	  //GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_0, GPIO_PIN_0);
		GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_1, GPIO_PIN_1);
	}
	else{
			if(timer >= 3000){
				UARTprintf("acabou o tempo!!\n");
			}
			
		apagaLeds();
	}
		
}



 
