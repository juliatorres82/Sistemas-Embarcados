#include <stdint.h>
#include <stdbool.h>
#include <stdbool.h>
#include "tx_api.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"
#include "buffer_circular.h"

TX_THREAD thread_plotagem, thread_trigger, thread_menu;
TX_BYTE_POOL my_byte_pool;
TX_MUTEX mutex_adc;
TX_EVENT_FLAGS_GROUP flags_botao;
uint32_t SystemClock;

enum Mode
{
		RUN = 0,
		STOP = 1,
		SINGLE_SHOT = 2
};

typedef struct struct_Config
{
		float escala_vertical;
		int escala_horizontal;
		float nivel_triger;
		int ordem_grandeza;
		bool borda_trigger;
		enum Mode modo_atual;
} Config;


// prototipo da função da thread
void thread_menu_entry(ULONG thread_input);
void thread_trigger_entry(ULONG thread_input);
void thread_plotagem_entry(ULONG thread_input);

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

		// Pega 2048 bytes a partir do endereço livre (first_unused_memory) ---> verificar o tamanho da memória
    tx_byte_pool_create(&my_byte_pool, "byte pool 0", first_unused_memory, 16384);

		// ALOCANDO A MEMÓRIA DA PILHA (STACK) DA THREAD ---> verificar o tamanho da memória
    tx_byte_allocate(&my_byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);

		// Depois temos que acertar a prioridade 
    tx_thread_create(&thread_menu, "Thread Menu", thread_menu_entry, 0, pointer, 1024, 1, 1, TX_NO_TIME_SLICE, TX_AUTO_START);

		tx_byte_allocate(&my_byte_pool, (VOID **) &pointer, 2048, TX_NO_WAIT);

		// Depois temos que acertar a prioridade 
    tx_thread_create(&thread_plotagem, "Thread Plotagem", thread_plotagem_entry, 0, pointer, 1024, 1, 1, TX_NO_TIME_SLICE, TX_AUTO_START);

		// ALOCANDO A MEMÓRIA DA PILHA (STACK) DA THREAD ---> JT: verificar o tamanho da memória
    tx_byte_allocate(&my_byte_pool, (VOID **) &pointer, 1024, TX_NO_WAIT);

		// AA: Depois temos que acertar a prioridade 
    tx_thread_create(&thread_trigger, "Thread Trigger", thread_trigger_entry, 0, pointer, 1024, 1, 1, TX_NO_TIME_SLICE, TX_AUTO_START);

		tx_mutex_create(&mutex_adc, "Mutex ADC", TX_INHERIT);

		tx_event_flags_create(&flags_botao, "Flags Botoes");
}

void thread_menu_entry(ULONG thread_input)
{
		// A API do ThreadX exige o parâmetro 'thread_input', mas como não vamos usar,
    // fazemos um cast para void
    (void)thread_input;
		while(1)
		{
			
			// apresenta a tela com os valores da strug_config
			
			// ESTADO: MENU-NAVEGAÇÃO
			// Thread faz get no Flags_botões
					// Ve se o botão foi setado
							// Se sim, muda para o estado Menu edição 
							// Se não, verifica o JoiStick
									
			
			// ESTADO: MENU-EDIÇÃO
			// Verifica o JoyStick
			// Get na flag de eventos
				// Se apertou, MENU-NAVEGAÇÃO
			
		}   
}

void thread_trigger_entry(ULONG thread_input)
{
		// A API do ThreadX exige o parâmetro 'thread_input', mas como não vamos usar,
    // fazemos um cast para void
    (void)thread_input;
		while(1)
		{
			// do something
		}   
}

void thread_plotagem_entry(ULONG thread_input)
{
		// A API do ThreadX exige o parâmetro 'thread_input', mas como não vamos usar,
    // fazemos um cast para void
    (void)thread_input;
		while(1)
		{
			// do something
		}   
}