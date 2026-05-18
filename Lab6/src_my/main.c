#include <stdint.h>
#include <stdbool.h>
#include "tx_api.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/systick.h"
#include "inc/hw_memmap.h"

TX_THREAD T1; // ponteiro para a thread
TX_THREAD T2;
TX_THREAD T3;
TX_MUTEX mutex;
TX_BYTE_POOL byte_pool;
uint32_t SystemClock;

void blink_led(uint8_t led, uint32_t repetitions);

/* utilizamos variáveis globais para temporizar uma iteração do laço da função "blink_leds()";
como, na segunda parte do laboratório, não podemos utilizar recursos que não sejam thread safe
e não precisaremos mais contabilizar o tempo, as variáveis para o cálculo (e a forma como foi calculado)
foi comentada, mas mantida para documentação.
*/
volatile uint32_t init;
volatile uint32_t end;
volatile int32_t timer;

void thread_1(ULONG input);
void thread_2(ULONG input);
void thread_3(ULONG input);

int main(void)
{

	//habilitando o clock do sistema:
  SystemClock = SysCtlClockFreqSet((SYSCTL_XTAL_25MHZ | 
                                      SYSCTL_OSC_MAIN | 
                                      SYSCTL_USE_PLL | 
                                      SYSCTL_CFG_VCO_480), 100000000); //10 ns por clock
	
	//habilitando todos os periféricos que vamos utilizar (led 1, 2 e 3):
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPION); //d1 e d2
	SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF); //d3 e d4
	
	GPIOPinTypeGPIOOutput(GPIO_PORTN_BASE, GPIO_PIN_1);
	GPIOPinTypeGPIOOutput(GPIO_PORTN_BASE, GPIO_PIN_0);
	GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_4);
	GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_0);
	
	//habilitando systick:
	SysTickPeriodSet(100000); // 1 ms (clock de 100 MHz)
	SysTickEnable();
	
	
	/*while(1){
		blink_led(1, 100);
		blink_led(2, 100);
		blink_led(3, 100);
		blink_led(4, 100);
	}
*/

	//inicializar kernel:
	tx_kernel_enter();
}

void tx_application_define(void *first_unused_memory)
{
    CHAR *pointer;
	
		//o pool vai ser de 1024 * 4 = 4096 (3 pilhas de 1024 bytes + espaço livre)
    tx_byte_pool_create(&byte_pool, "byte pool 0", first_unused_memory, 4096);
	
	 //IMPLEMENTAÇÕES:
	
	 // inicial ---- (T1 de maior prioridade e T3 mais baixa. Sem time slice):
	  /*
	  //alocando espaço para cada thread no block pool e criando thread 1:
    tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T1, "thread 1", thread_1, 0, pointer, 1024, 1, 1, TX_NO_TIME_SLICE, TX_AUTO_START); // prioridade mais alta
	
	  tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T2, "thread 2", thread_2, 0, pointer, 1024, 2, 2, TX_NO_TIME_SLICE, TX_AUTO_START);
	
		tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T3, "thread 3", thread_3, 0, pointer, 1024, 3, 3, TX_NO_TIME_SLICE, TX_AUTO_START);
	  */
	
		//a) time-slice de 50ms e IGUAL prioridade:
		/*
	  //alocando espaço para cada thread no block pool e criando thread 1:
    tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T1, "thread 1", thread_1, 0, pointer, 1024, 1, 1, 5, TX_AUTO_START); // prioridade mais alta
	
	  tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T2, "thread 2", thread_2, 0, pointer, 1024, 1, 1, 5, TX_AUTO_START);
	
		tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T3, "thread 3", thread_3, 0, pointer, 1024, 1, 1, 5, TX_AUTO_START);
	  */
		
		
		//b) desabilitando preemption threshold (PARAMETRO = 0) e prioridades: T1 > T2 > T3:
			
    tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T1, "thread 1", thread_1, 0, pointer, 1024, 1, 0, TX_NO_TIME_SLICE, TX_AUTO_START); // prioridade mais alta
	
	  tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T2, "thread 2", thread_2, 0, pointer, 1024, 2, 0, TX_NO_TIME_SLICE, TX_AUTO_START);
	
		tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T3, "thread 3", thread_3, 0, pointer, 1024, 3, 0, TX_NO_TIME_SLICE, TX_AUTO_START);
	  
		
		/*c) Prioridades: T1 > T2 > T3; preempção de acordo com a  prioridade.
    tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T1, "thread 1", thread_1, 0, pointer, 1024, 1, 1, TX_NO_TIME_SLICE, TX_AUTO_START); // prioridade mais alta
	
	  tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T2, "thread 2", thread_2, 0, pointer, 1024, 2, 2, TX_NO_TIME_SLICE, TX_AUTO_START);
	
		tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T3, "thread 3", thread_3, 0, pointer, 1024, 3, 3, TX_NO_TIME_SLICE, TX_AUTO_START);
		*/
		
		/*d) mutex compartilhado enrte t1 e t3; sem herança de prioridade
		tx_mutex_create(&mutex, " mutex", TX_NO_INHERIT);
		
		tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T1, "thread 1", thread_1, 0, pointer, 1024, 1, 1, TX_NO_TIME_SLICE, TX_AUTO_START); // prioridade mais alta
	
	  tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T2, "thread 2", thread_2, 0, pointer, 1024, 2, 2, TX_NO_TIME_SLICE, TX_AUTO_START);
	
		tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T3, "thread 3", thread_3, 0, pointer, 1024, 3, 3, TX_NO_TIME_SLICE, TX_AUTO_START);
		*/
		
		/*
		//e) mutex compartilhado entre t1 e t3 COM herança de prioridade
		tx_mutex_create(&mutex, " mutex", TX_INHERIT);
		
		tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T1, "thread 1", thread_1, 0, pointer, 1024, 1, 1, TX_NO_TIME_SLICE, TX_AUTO_START); // prioridade mais alta
	
	  tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T2, "thread 2", thread_2, 0, pointer, 1024, 2, 2, TX_NO_TIME_SLICE, TX_AUTO_START);
	
		tx_byte_allocate(&byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);
		tx_thread_create(&T3, "thread 3", thread_3, 0, pointer, 1024, 3, 3, TX_NO_TIME_SLICE, TX_AUTO_START);
		*/
		
}

void off_leds(){
  //função para apagar TODOS os leds (N0, N1, F4, F0)
	GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_1 | GPIO_PIN_0, 0);
	GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_4 | GPIO_PIN_0, 0);
}

void blink_led(uint8_t led, uint32_t repetitions){
	
	uint32_t port_base;
	uint8_t pin;
	
	switch (led){
		case 1:
			port_base = GPIO_PORTN_BASE; 
			pin = GPIO_PIN_1;
			break;
		
		case 2: 
			port_base = GPIO_PORTN_BASE; 
			pin = GPIO_PIN_0;
			break;
		
		case 3:
			port_base = GPIO_PORTF_BASE; 
			pin = GPIO_PIN_4;
			break;
		
		case 4:
			port_base = GPIO_PORTF_BASE; 
		  pin = GPIO_PIN_0;
			break;
	}
	
	
	for(uint32_t counter = 0; counter < repetitions; counter++){
		//init = SysTickValueGet();
		GPIOPinWrite(port_base, pin, pin); //acende led especificado
		off_leds(); //apaga todos os leds
		//end = SysTickValueGet();
		
		//analisando o tempo final (signed para desconsiderarmos os valores <0):
		//timer = init - end;
	}
	
}
// IMPLEMENTAÇÕES DAS THREADS SEM MUTEX: 

// PARTE B DO LAB : considerando que o tempo de execução
//de uma iteração do loop foi 0x2D e cada ciclo de clock foi
//setado para 10 ns, temos 450 ns por iteração.

void thread_1 (ULONG input){
	while(1){
		//executa por 300 ms, logo: 300 ms/450 ns ~= 666666
		blink_led(1, 666666);
		//default tick: 100 Hz
		tx_thread_sleep(70);
	}
}

void thread_2 (ULONG input){
	while(1){
		//executa por 500 ms, logo: 500 ms/450 ns ~= 1111111
		blink_led(2, 1111111);
		tx_thread_sleep(100); 
		//tx_thread_sleep(70);
	}
}

void thread_3 (ULONG input){
	while(1){
		//executa por 800 ms, logo: 800 ms/450 ns ~= 1777777
		blink_led(3, 1777777);
		tx_thread_sleep(320);
		//tx_thread_sleep(70);
	}
}


/* IMPLEMENTAÇÕES DAS THREADS COM MUTEX: */

// PARTE B DO LAB : considerando que o tempo de execução
//de uma iteração do loop foi 0x2D e cada ciclo de clock foi
//setado para 10 ns, temos 450 ns por iteração.

/*
void thread_1 (ULONG input){
	while(1){
		tx_mutex_get(&mutex, TX_WAIT_FOREVER);
		blink_led(1, 333333); //pisca pela metade do tempo
		tx_mutex_put(&mutex); //libera o mutex
		blink_led(1, 333333);
		tx_thread_sleep(70);
	}
}

void thread_2 (ULONG input){
	while(1){
		//executa por 500 ms, logo: 500 ms/450 ns ~= 1111111
		blink_led(2, 1111111);
		tx_thread_sleep(100);
	}
}

void thread_3 (ULONG input){
	while(1){
		tx_mutex_get(&mutex, TX_WAIT_FOREVER); //tenta pegar o mutex
		blink_led(3, 888888);
		tx_mutex_put(&mutex);
		blink_led(3, 888888);
		tx_thread_sleep(320);
	}
}

*/

