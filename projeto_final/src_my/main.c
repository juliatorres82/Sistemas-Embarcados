#include <stdint.h>
#include <stdbool.h>
#include "tx_api.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"

TX_THREAD my_led_thread;
TX_BYTE_POOL my_byte_pool;
uint32_t SystemClock;

// prototipo da função da thread
void led_thread_entry(ULONG thread_input);

int main(void)
{
		// Configuração do clock
    SystemClock = SysCtlClockFreqSet((SYSCTL_XTAL_25MHZ | 
                                      SYSCTL_OSC_MAIN | 
                                      SYSCTL_USE_PLL | 
                                      SYSCTL_CFG_VCO_480), 120000000);

		// Configuração do periférico
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPION);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPION)); // Espera a porta ligar
    GPIOPinTypeGPIOOutput(GPIO_PORTN_BASE, GPIO_PIN_1);

		// Passando controle para o kernel
    tx_kernel_enter();

    while(1);
}

// O ThreadX chama esta função automaticamente após o tx_kernel_enter

void tx_application_define(void *first_unused_memory)
{
    CHAR *pointer;

		// Pega 2048 bytes a partir do endereço livre (first_unused_memory)
    tx_byte_pool_create(&my_byte_pool, "byte pool 0", first_unused_memory, 2048);

		// ALOCANDO A MEMÓRIA DA PILHA (STACK) DA THREAD
    tx_byte_allocate(&my_byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);

		// CRIANDO A THREAD
    tx_thread_create(&my_led_thread, "LED Thread", led_thread_entry, 0, pointer, 1024, 1, 1, TX_NO_TIME_SLICE, TX_AUTO_START);
}

void led_thread_entry(ULONG thread_input)
{
		// A API do ThreadX exige o parâmetro 'thread_input', mas como não vamos usar,
    // fazemos um cast para void
    (void)thread_input;
	
		
    uint8_t led_estado = 0;

    while(1)
    {
        if (led_estado == 0) {
            led_estado = GPIO_PIN_1; // Liga
        } else {
            led_estado = 0;          // Desliga
        }
				
        // Escreve o estado calculado diretamente no registrador físico da porta N
        GPIOPinWrite(GPIO_PORTN_BASE, GPIO_PIN_1, led_estado);

        tx_thread_sleep(100);
    }
}