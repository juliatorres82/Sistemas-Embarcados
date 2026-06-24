#include <stdint.h>
#include <stdbool.h>
#include <stdbool.h>
#include "tx_api.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"
#include "buffer_circular.h"
#include "config.h"
#define FLAG_BOTAO_1 0x01
#define FLAG_BOTAO_2 0x02
#define FLAG_RETOMAR_PLOTAGEM 0x04

TX_THREAD thread_plotagem, thread_trigger, thread_menu;
TX_BYTE_POOL my_byte_pool;
TX_MUTEX mutex_adc;
TX_EVENT_FLAGS_GROUP flags_botao;
uint32_t SystemClock;

typedef enum {
    MENU_NAVEGACAO,
    MENU_EDICAO
} EstadoMenu;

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

// serve para realizarmos uma conversao rapida do ENUM para o valor real em microssegundos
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

Config configuracao_global;

int main(void)
{
		configuracao_global.escala_vertical = VOLTS_1_0;
    configuracao_global.escala_horizontal = TIMEBASE_1MS; 
    configuracao_global.nivel_trigger = 1.5f;             
    configuracao_global.borda_trigger = BORDA_SUBIDA;     
    configuracao_global.modo_atual = RUN;
	
		// Configuração do clock
    SystemClock = SysCtlClockFreqSet((SYSCTL_XTAL_25MHZ | 
                                      SYSCTL_OSC_MAIN | 
                                      SYSCTL_USE_PLL | 
                                      SYSCTL_CFG_VCO_480), 120000000);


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
		
		EstadoMenu estado_atual = MENU_NAVEGACAO;
		
		/* indice do cursor:
		Escala Vertical = 0
		Escala Horizontal = 1
		Nivel Trigger = 2
		Borda Trigger = 3
		Voltar = 4
		*/
		uint8_t indice_cursor = 0;
	
		// invocar funcoes para desenhar o fundo estatico de menu
		
	while(1)
		{
			// Le as variaveis de struc_config global e apresenta na tela
				
			if (estado_atual == MENU_NAVEGACAO)
			{
					ULONG flags_recebidas;
				
					UINT status_flags = tx_event_flags_get(&flags_botao, 
                                                   (FLAG_BOTAO_1 | FLAG_BOTAO_2), 
                                                   TX_OR_CLEAR, 
                                                   &flags_recebidas, 
                                                   5);// timeout de 5 ticks
					if (status_flags == TX_SUCCESS)
					{		// se for o botão 2 (ent é voltar na hora)
							if(flags_recebidas & FLAG_BOTAO_2)
							{
									// limpa a tela
									// avisa a flag plotagem e se suspende
									tx_event_flags_set(&flags_botao, FLAG_RETOMAR_PLOTAGEM, TX_OR);
									tx_thread_suspend(&thread_menu); 
							}
							else if (flags_recebidas & FLAG_BOTAO_1)
							{
									if (indice_cursor == 4)
									{
											// limpa a tela
											// avisa a flag plotagem e se suspende
											tx_event_flags_set(&flags_botao, FLAG_RETOMAR_PLOTAGEM, TX_OR);
											tx_thread_suspend(&thread_menu);
									}
									else
									{
											estado_atual = MENU_EDICAO;
									}		
							}
					}
					else // se der timeout (não foi apertado botão)
					{
							uint32_t eixo_y = 2000; // <------------------------- VALOR FICTICIO, tenho que alterar dps que implementar a leitura do Joystick
							
							if (eixo_y > 3000) // esse valor me baseiei no que colocamos no lab 4a
							{
									if (indice_cursor == 0)
									{
											indice_cursor = 4;
									}
									else
										indice_cursor--;
							}
							else if (eixo_y < 1000) // esse valor me baseiei no que colocamos no lab 4a
							{
									if (indice_cursor == 4)
									{
											indice_cursor = 0;
									}
									else
										indice_cursor++;
							}	
					}
			}
			else if (estado_atual == MENU_EDICAO)
			{
					ULONG flags_recebidas = 0;
				
					UINT status_flags = tx_event_flags_get(&flags_botao,
																											(FLAG_BOTAO_1), // isso quer dizer que nesse estado vamos olhar apenas para um dos botoes
																											TX_OR_CLEAR,
																											&flags_recebidas,
																											5);// timeout de 5 ticks
				
					if (status_flags == TX_SUCCESS)
            {
                // Sai do modo de edição e volta para a navegação
                estado_atual = MENU_NAVEGACAO;
            }
					
					uint32_t eixo_x = 2000; // <------------------------- VALOR FICTICIO, tenho que alterar dps que implementar a leitura do Joystick
					
					if (eixo_x > 3000)
					{
							switch (indice_cursor)
							{
									case 0: // Escala Vertical
											if (configuracao_global.escala_vertical < (VOLTS_MAX_OPTIONS - 1))
													configuracao_global.escala_vertical++;
											break;
											
									case 1: // Escala Horizontal
											if (configuracao_global.escala_horizontal < (TIMEBASE_MAX_OPTIONS - 1))
													configuracao_global.escala_horizontal++;
											break;
											
									case 2: // Nivel Trigger
											if (configuracao_global.nivel_trigger < 3.0f)
													configuracao_global.nivel_trigger += 0.1f; // Incremento de 0.1V
											break;
											
									case 3: // Borda Trigger
											// Como é boolean/enum de 2 opções, direita garante Borda de Subida
											configuracao_global.borda_trigger = BORDA_SUBIDA; 
											break;
							}
					}
					// se: <- (Esquerda) - Decrementa levando em conta os limites
					else if (eixo_x < 1000)
					{
							switch (indice_cursor)
							{
									case 0: // Escala Vertical
											if (configuracao_global.escala_vertical > 0)
													configuracao_global.escala_vertical--;
											break;
											
									case 1: // Escala Horizontal
											if (configuracao_global.escala_horizontal > 0)
													configuracao_global.escala_horizontal--;
											break;
											
									case 2: // Nivel Trigger
											if (configuracao_global.nivel_trigger > 0.0f) // Limite inferior (ex: 0V)
													configuracao_global.nivel_trigger -= 0.1f;
											break;
											
									case 3: // Borda Trigger
											// Esquerda garante Borda de Descida
											configuracao_global.borda_trigger = BORDA_DESCIDA; 
											break;
							}
					}
			}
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