#include <stdint.h>
#include <stdbool.h>
#include <stdbool.h>
#include "tx_api.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"
#include "buffer_circular.h"
#include "config.h"

TX_THREAD thread_plotagem, thread_trigger, thread_menu;
TX_BYTE_POOL my_byte_pool;
TX_MUTEX mutex_adc;
TX_EVENT_FLAGS_GROUP flags_botao;
uint32_t SystemClock;

// essa tabela serve para realizarmos uma conversao rapida do ENUM para o valor real
const float LUT_EscalaVertical[VOLTS_MAX_OPTIONS] = 
{
    0.5f,  // Índice 0 (VOLTS_0_5)
    1.0f,  // Índice 1 (VOLTS_1_0)
    1.5f,  // Índice 2 (VOLTS_1_5)
    2.0f,  // Índice 3 (VOLTS_2_0)
    2.5f,  // Índice 4 (VOLTS_2_5)
    3.0f   // Índice 5 (VOLTS_3_0)
};

// guarda o valor real da escala em microssegundos
const uint32_t LUT_EscalaHorizontal_us[TIMEBASE_MAX_OPTIONS] = 
{
    100,      // TIMEBASE_100US
    200,      // TIMEBASE_200US
    500,      // TIMEBASE_500US
    1000,     // TIMEBASE_1MS
    2000,     // TIMEBASE_2MS
    5000,     // TIMEBASE_5MS
    10000,    // TIMEBASE_10MS
    20000,    // TIMEBASE_20MS
    50000     // TIMEBASE_50MS
};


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
    (void)thread_input;
		
		// 1. Declara variaveis:
		// variaveis de estado: EDICAO e NAVEGACAO
		// indice do cursor:
		/*
		Escala Vertical = 0
		Escala Horizontal = 1
		Nivel Trigger = 2
		Borda Trigger = 3
		*/
	
		// invocar funcoes para desenhar o fundo estatico de menu
		while(1)
		{
			// 2. Le as variaveis de struc_config global e apresenta na tela
			
			// 3. Começa no estado NAVEGACAO:	

			// DAQUI PARA BAIXO NAO CONFIE, meu cerebro cansou... vou dormir, amanhã revejo!!!
			
			// ESTADO: MENU-NAVEGAÇÃO
			// Thread faz get no Flags_botões
					// Ve se o botão foi setado
							// Se sim, muda para o estado MENU-EDIÇÃO 
							// Se não, verifica o JoiStick
								// Se moveu para cima: vai para a opção de cima
								// Se moveu para baixo: vai para a opção de baixo
			
			// ESTADO: MENU-NAVEGAÇÃO
			// Ve
			// Thread faz get no Flags_botões
					// Ve se o botão foi setado
							// Se sim, muda para o estado MENU-EDIÇÃO 
							// Se não, verifica o JoiStick
								// Se moveu para cima: vai para a opção de cima
								// Se moveu para baixo: vai para a opção de baixo
			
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