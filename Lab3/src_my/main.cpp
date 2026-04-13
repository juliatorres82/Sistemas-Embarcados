#include <stdint.h>
#include <stdbool.h>

// Includes da TivaWare necessários para a UART e Clock
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/uart.h"
#include "driverlib/rom_map.h"
#include "utils/uartstdio.h"

// ----------------------------------------------------
// DEFINIÇÕES E VARIÁVEIS GLOBAIS
// ----------------------------------------------------

// Avisamos o compilador C++ que essa função está no arquivo Assembly
extern "C" uint16_t EightBitHistogram(uint16_t width, uint16_t height, uint8_t * p_image, uint16_t * p_histogram);

// Definições para o contador de ciclos DWT do Cortex-M4
#define DEMCR              (*((volatile uint32_t *)0xE000EDFC))
#define DEMCR_TRCENA       0x01000000
#define DWT_CTRL           (*((volatile uint32_t *)0xE0001000))
#define DWT_CTRL_CYCCNTENA 0x00000001
#define DWT_CYCCNT         (*((volatile uint32_t *)0xE0001004))


#define WIDTH0 4
#define HEIGHT0 3

#define WIDTH1 160
#define HEIGHT1 120


// Imagem de teste 0 (3x4)
const uint8_t image0[HEIGHT0][WIDTH0] = {
    { 20, 16, 16, 18 },
    { 255, 255, 0, 0 },
    { 32, 32, 32, 32 }
};


extern "C" const uint8_t image1[HEIGHT1][WIDTH1];

uint32_t g_ui32SysClock;      // Variável global do clock
uint16_t meu_histograma[256]; // VETOR GLOBAL (Salva a nossa Pilha de um Stack Overflow)

// ----------------------------------------------------
// FUNÇÕES
// ----------------------------------------------------

// Função resgatada do Lab 2 para ligar a UART
void ConfigureUART(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1); 
    UARTStdioConfig(0, 115200, g_ui32SysClock);
}

// ----------------------------------------------------
// FUNÇÃO PRINCIPAL
// ----------------------------------------------------
int main(int argc, char ** argv)
{
    // Inicialização do clock (120MHz)
    g_ui32SysClock = MAP_SysCtlClockFreqSet((SYSCTL_XTAL_25MHZ |
                                             SYSCTL_OSC_MAIN |
                                             SYSCTL_USE_PLL |
                                             SYSCTL_CFG_VCO_240), 120000000);

    // Configura e liga o cabo serial
    ConfigureUART();

    // 3. Imprime mensagem inicial
    UARTprintf("Iniciando o teste do Histograma em Assembly...\n\n");
    
		// Ligar e zerar o contador DWT do hardware
		DEMCR |= DEMCR_TRCENA;          // Habilita o bloco de Trace do processador
		DWT_CYCCNT = 0;                 // Zera o cronômetro 
		DWT_CTRL |= DWT_CTRL_CYCCNTENA; // Dá o "play" no contador de ciclos 
	
		// Anota o valor inicial
		volatile uint32_t tempo_inicial = DWT_CYCCNT;
	
    // Chama a sua função EM ASSEMBLY
    uint16_t pixels_processados = EightBitHistogram(WIDTH1, HEIGHT1, (uint8_t*)image1, meu_histograma);

		// Salva o tempo final após o retorno
		volatile uint32_t tempo_final = DWT_CYCCNT;
		volatile uint32_t total_clocks = tempo_final - tempo_inicial;
		
    // Imprime a quantidade de pixels processados
    UARTprintf("Pixels processados: %u\n\n", pixels_processados);

		// Imprimir o desempenho
		UARTprintf("Tempo de execucao: %u clocks do processador\n\n", total_clocks);
		
    // Varre o vetor e imprime os resultados (ignorando os zeros)
    UARTprintf("--- RESULTADO DO HISTOGRAMA ---\n");
    for (int i = 0; i < 256; i++) {
        if (meu_histograma[i] > 0) {
            UARTprintf("Tom %d: %u pixels\n", i, meu_histograma[i]);
        }
    }
    UARTprintf("-------------------------------\n\n");

    return 0;

}