# Relatório do Lab 2
**Disciplina de Sistemas Embarcados – Prof. Douglas Renaux**

**Autores:** André Augustin e Julia Torres  
**Versão:** 29-Mar-2026

---

## Introdução
Este relatório descreve o processo de desenvolvimento e implementação de uma aplicação embarcada de medição de tempo de resposta, utilizando a placa de desenvolvimento EK-TM4C1294XL (Tiva C Series) da Texas Instruments. O experimento consiste na criação de um sistema interativo que desafia o usuário a reagir a um estímulo visual (LED) e captura, com precisão de hardware, o intervalo de tempo até o acionamento de um periférico de entrada (botão SW2).

## Planejamento das fases do processo de desenvolvimento

### Fase 1 - pesquisa e fundamentação (setup do projeto):
* **Estudo do Hardware e Datasheet:** Identificação dos pinos de entrada (SW2) e saída (LEDs) na placa EK-TM4C1294XL e compreensão do mapeamento de memória.
* **Análise de Exemplos (TivaWare):** Estudo dos projetos project0 (GPIO e Clock) e watchdog (Interrupções e ISRs em Flash) para extrair os padrões de inicialização necessários.
* **Configuração do Ambiente:** Criação do projeto do zero no Keil µVision, configurando as bibliotecas (driverlib), caminhos de inclusão e o depurador ICDI.

### Fase 2 - projeto e especificação:
* **Definição da Lógica do Jogo:** Modelagem do comportamento do sistema (ex: estado de espera, ativação do estímulo visual, contagem de tempo e tratamento do clique).
* **Design de Software:** Planejamento da Máquina de Estados e definição das funções que atuarão como Rotinas de Serviço de Interrupção (ISRs).

### Fase 3 - implementação:
* **Inicialização de Sistema:** Codificação da frequência do clock do sistema e ativação dos periféricos GPIO.
* **Implementação de Interrupções:** Configuração do controlador de interrupção (NVIC) para o botão SW2, definindo prioridades e vinculando a ISR no vetor de interrupções.
* **Lógica de Medição:** Desenvolvimento do algoritmo que captura o "timestamp" inicial e final para calcular o tempo de reação do usuário.

### Fase 4: validação e entrega:
* **Teste e Depuração:** Uso do modo Debug do Keil para verificar o estado dos registradores e validar se a interrupção está sendo disparada corretamente.
* **Refinamento do Relatório:** Documentação dos resultados e dificuldades encontradas.
* **Sincronização:** Upload do código-fonte para o repositório GitHub e submissão final do relatório em formato Markdown.

## Definição do problema a ser resolvido
A solução projetada consiste em um sistema de tempo real que utiliza a infraestrutura de hardware da placa Tiva C para gerenciar o ciclo de vida de um teste de reflexo. O funcionamento baseia-se em uma máquina de estados lógica, onde o processador permanece em um estado de prontidão até que um estímulo visual, representado pelo acionamento de um LED onboard, sinalize ao usuário o início da cronometragem. Para garantir a precisão exigida e evitar as latências inerentes ao método de varredura convencional, a captura da resposta do usuário é delegada inteiramente ao controlador de interrupções do ARM Cortex-M4.

No núcleo da implementação, a biblioteca TivaWare é utilizada para configurar o sistema de clock e inicializar os periféricos de GPIO necessários. O botão SW2 é configurado com um resistor de pull-up interno e programado para disparar uma interrupção na borda de descida. Isso significa que, no momento exato em que o usuário pressiona o botão, a execução do programa principal é suspensa e o controle é transferido para uma Rotina de Serviço de Interrupção (ISR) específica. Esta rotina é responsável por registrar o instante da interação, permitindo que o software calcule a diferença temporal entre o acionamento do LED e o sinal de interrupção do hardware.

Além do tratamento de eventos, a especificação prevê a utilização de timers internos ou ciclos de clock para a base de tempo, assegurando que o resultado final reflita com fidelidade o desempenho do usuário. A interação é finalizada com o processamento do dado coletado, que pode ser sinalizado visualmente através dos LEDs da placa, indicando a conclusão de um ciclo de teste bem-sucedido. Toda a arquitetura do firmware é desenvolvida de forma modular no ambiente Keil uVision, priorizando a eficiência do uso da CPU e a confiabilidade na detecção dos sinais externos de I/O.

## Especificação da solução
O sistema inicia uma contagem de tempo em milissegundos utilizando o SysTick_Handler. O jogo sinaliza o início através da UART e aciona o LED (pino PN1) por um período de 1000ms. A captura do tempo de resposta ocorre de forma imediata através da função GPIOJ_Handler, que reage à borda de descida do botão SW2 (pino PJ1), interrompendo o ciclo de execução para registrar o valor atual da variável timer e enviá-lo via terminal serial.

O projeto utiliza a biblioteca TivaWare com chamadas diretas via MAP_ e ROM_ para otimização de performance. A frequência de operação foi travada em 120 MHz via PLL. Uma restrição importante observada no código é o uso de variáveis volatile (timer, botao_pressionado), garantindo que o compilador não otimize essas variáveis que são alteradas dentro das ISRs.
## Teste e depuração
O plano de testes foi elaborado para validar a integridade da lógica do jogo e a precisão das grandezas físicas configuradas no microcontrolador. A estratégia de depuração divide-se em verificações de software via IDE e validações externas de hardware.

* **Validação da frequência de clock:** Para garantir que o sistema está operando a 120 MHz conforme planejado via PLL, a primeira verificação é feita em tempo de execução utilizando a ferramenta Watch Window do Keil. Ao inspecionar a variável `g_ui32SysClock` após a chamada da função `MAP_SysCtlClockFreqSet`, o valor deve ser exatamente 120.000.000. Uma prova real adicional consiste em observar o comportamento do LED e da UART. Como o SysTick e o Baud Rate dependem diretamente do clock do sistema, qualquer erro na configuração da frequência resultaria em caracteres ilegíveis no terminal serial (devido ao mismatch de baud rate) ou em um piscar de LED visivelmente acelerado ou lento. Se a comunicação UART a 115200 bps está estável e legível, é uma evidência técnica de que o clock do sistema está correto.
* **Garantia da precisão das medidas de tempo:** A precisão do timer em milissegundos é garantida pela calibração do SysTick. Para validar se 1ms no software corresponde a 1ms no mundo real, o teste planejado consiste em utilizar um cronômetro externo para medir o tempo em que o LED PN1 permanece aceso. No código, o LED é mantido por 1000 unidades do timer; portanto, ele deve permanecer aceso por exatamente 1 segundo.
* **Testes funcionais e de regressão:** Os testes de comportamento da lógica do jogo foram realizados seguindo os cenários abaixo:
    * **Cenário 1:** O usuário pressiona SW2 enquanto o LED está aceso. Verifica-se se o timer para de incrementar e se o valor é enviado corretamente pela UART.
    * **Cenário 2:** O usuário não pressiona o botão. Verifica-se se o sistema imprime "acabou o tempo!!" após 3000ms e apaga os LEDs, retornando ao estado inicial.
    * **Cenário 3:** Verifica-se se a `GPIOJ_Handler` limpa corretamente o sinal de interrupção com `MAP_GPIOIntClear`. Se não limpasse, o processador ficaria preso na ISR, impedindo o jogo de reiniciar.

---

## Questões

**As funções do TivaWare “sabem” se adaptar aos diferentes modelos de processadores da família TM4C. De que maneira informamos ao ambiente de compilação qual o processador que estamos usando?**

Mesmo que existam muitos microcontroladores diferentes da mesma família Tiva, podemos configurar dentro da aba **"Options for Target" > "C/C++" > "Preprocessor Symbols"** o modelo exato que estamos utilizando. Como em arquivos de mapeamento (como o `hw_ints.h`), as definições são configuradas conforme o símbolo de pré-processamento definido (com `if-else`), o GPIO é identificado conforme as posições de memória correspondentes do processador daquela família.

![Options for target](imagens/img01.png) 
![hw_ints.h file](imagens/img02.png)

### O que significa o prefixo "MAP_" antes das chamadas de funções do TivaWare?

O prefixo **`MAP_`** é uma macro de seleção inteligente que otimiza o uso da memória do microcontrolador. Ele funciona verificando se uma determinada função da biblioteca TivaWare já está gravada de fábrica na **memória ROM** do chip.

#### Funcionamento Lógico:
A biblioteca utiliza diretivas de compilação para decidir qual caminho seguir:
1.  **Caminho ROM:** Se a função existir na ROM (ex: `ROM_SysCtlPeripheralEnable`), a macro redireciona a chamada para lá. Isso economiza espaço precioso na **memória Flash**, já que o código da função não precisa ser copiado para o binário final.
2.  **Caminho Flash:** Se a função não estiver disponível na ROM ou se for uma versão mais recente/corrigida, a macro aponta para a implementação na Flash (a função padrão da biblioteca).

#### Exemplo de implementação interna no TivaWare:
```c
/* Se a função está disponível na ROM do microprocessador */
#ifdef ROM_SysCtlPeripheralEnable      
    /* Então use a versão da ROM, economizando memória Flash */
    #define MAP_SysCtlPeripheralEnable ROM_SysCtlPeripheralEnable 
#else
    /* Senão, utilize a implementação da biblioteca (Flash) */
    #define MAP_SysCtlPeripheralEnable SysCtlPeripheralEnable
#endif

```
## Processo de Inicialização (Boot Sequence)

Para compreender o processo de inicialização que ocorre antes da função `main` ser chamada, a configuração de depuração foi ajustada para desmarcar a opção **“Run to main”**. Isso permitiu a execução passo a passo, em Assembly, de todo o fluxo inicial.

### 1. Inicialização e Tabela de Vetores (Hardware)
Antes da execução da primeira instrução de software (`Reset_Handler`) mostrada no Keil, o próprio hardware do microcontrolador Cortex-M4 realiza uma inicialização autônoma. Ao receber o sinal de reset, o processador acessa o endereço base da memória Flash (`0x00000000`).

Como validado experimentalmente durante a depuração, o hardware realiza as seguintes leituras:
* **Stack Pointer (R13 - SP):** O hardware lê os primeiros 4 bytes da tabela para carregar o valor inicial da pilha.
* **Program Counter (R15 - PC):** Em seguida, lê os próximos 4 bytes para carregar o endereço da rotina de reset, o `Reset_Handler`.

Esse processo é comprovado ao compararmos os valores iniciais dos registradores **SP** e **PC** na janela *Registers* com os valores reais gravados fisicamente nos endereços `0x00000000` e `0x00000004` da memória Flash (visualizados na janela *Memory 1*). Os valores coincidem perfeitamente, demonstrando que a Tabela de Vetores foi lida corretamente pelo hardware para dar início ao software.

![Registers window](imagens/img03.png)  
![Memory 1 - memória flash](imagens/img04.png)  

### 2. Configuração Primária de Hardware (SystemInit)
Imediatamente após o `Reset_Handler` assumir o controle da execução, o código em Assembly prepara um desvio para a rotina `SystemInit`. Conforme observado durante a depuração:

![Disassembly](imagens/img05.png)  

* O endereço da função é carregado no registrador `R0`.
* O salto é efetuado através da instrução **BLX** (*Branch with Link and Exchange*).

O objetivo fundamental desta função é realizar o setup crítico de baixo nível do microcontrolador antes que o ambiente da linguagem C seja montado. No caso do TM4C1294XL (Cortex-M4F), a `SystemInit` é responsável por habilitar o **Coprocessador de Ponto Flutuante (FPU)** e configurar os pré-requisitos básicos do sistema. Ao finalizar essas ativações a nível de registrador, a execução retorna ao arquivo de startup para dar continuidade ao boot.

### 3. Inicialização do Ambiente C (__main e Scatter-Loading)
Após o retorno da configuração primária de hardware, o código de startup em Assembly prepara o salto final da inicialização.

![Reset_Handler function](imagens/img05.png)  

O endereço da rotina `__main` é carregado, e o salto é executado via instrução **BX** (*Branch and Exchange*).

É fundamental destacar que este não é o `main()` escrito pelo usuário, mas sim uma rotina interna da biblioteca do compilador C (*C Run-Time Library*). Esta etapa realiza o processo conhecido como **scatter-loading**, vital para o funcionamento do código C, executando duas tarefas em extensos loops de Assembly:
* **Copy Section (Dados RW):** Copia os valores iniciais das variáveis globais e estáticas da memória não-volátil (Flash) para a memória volátil (RAM).
* **Zero Fill (Seção BSS):** Preenche com zeros toda a área da RAM reservada para variáveis globais não inicializadas pelo programador.

### 4. Execução da Função Principal (main)
Somente após a conclusão de todo o processo de *scatter-loading* (cópia de variáveis e limpeza da área BSS) e com o ambiente de execução (RAM e Stack) perfeitamente estabilizado pela biblioteca C, ocorre o desvio final. A rotina interna `__main` realiza a chamada para a função `main()` desenvolvida no código-fonte.

![Depuração do código](imagens/img06.png)  

É neste exato momento que o microcontrolador inicia a execução da lógica primária da aplicação. A partir desta linha, o fluxo de controle passa a ser inteiramente ditado pelo usuário, iniciando a configuração específica dos periféricos (**SysTick, GPIOs, UART, Interrupções**) e, por fim, adentrando o loop infinito do sistema embarcado.

### Qual o papel do registrador VTOR de um Cortex-M4? Em que periférico integrado está localizado?
O registrador **VTOR** (*Vector Table Offset Register*, ou Registrador de Deslocamento da Tabela de Vetores) tem a função de permitir a realocação da Tabela de Vetores de Interrupção do Cortex-M4 para um novo endereço de memória.

Por padrão, logo após o reset, o hardware busca a Tabela de Vetores no endereço base `0x00000000`. No entanto, ao alterar o valor do VTOR, o programador pode informar ao processador que a tabela foi movida para outra região da memória (como outra área da Flash ou para a memória RAM). Isso é extremamente útil e necessário em sistemas que utilizam Bootloaders ou Sistemas Operacionais (RTOS), onde a aplicação principal não começa no endereço zero e precisa ter a sua própria tabela de interrupções independente da tabela do bootloader inicial.

Tratando-se de sua localização arquitetural, o VTOR não é um periférico externo mapeado na memória comum (como as portas GPIO ou a UART). Ele está localizado dentro de um periférico integrado essencial do próprio núcleo do processador ARM Cortex-M4, denominado **SCB** (*System Control Block* ou Bloco de Controle do Sistema). O SCB faz parte do *System Control Space* (SCS) e gerencia informações críticas do processador, controle de energia e, principalmente, o tratamento, realocação e priorização das exceções e interrupções do chip.

Durante o modo de depuração, é possível inspecionar o estado deste registrador acessando os periféricos do núcleo (*Core Peripherals*). Como ilustrado na captura de tela da janela *Nested Vectored Interrupt Controller* (NVIC):

![Vector Table Offset](imagens/img07.png)  

### Qual o valor do registrador VTOR e o que este valor significa?
O registrador VTOR encontra-se mapeado internamente. Neste projeto base, ele apresenta o valor de deslocamento nulo (`0x00000000`), confirmando fisicamente que a Tabela de Vetores está operando em sua posição original da memória Flash.

### Consultando o valor corrente do VTOR é possível saber se o vetor de exceções está na Flash ou na RAM?
Sim, consultando o valor corrente do registrador VTOR é perfeitamente possível determinar se a Tabela de Vetores está alocada na memória Flash ou na memória RAM. Isso ocorre porque o mapa de memória (*Memory Map*) da arquitetura do TM4C1294 divide fisicamente essas memórias em regiões com endereços base distintos. 

* A memória **Flash** (não-volátil) inicia-se no endereço `0x00000000`.
* A memória **SRAM** (volátil) inicia-se no endereço `0x20000000`.

Portanto, ao inspecionar o prefixo do endereço contido no VTOR, sabe-se imediatamente a localização da tabela: se o valor iniciar com `0x00...`, a tabela está na Flash; se iniciar com `0x20...`, a tabela foi realocada para a RAM.

### Que funções do TivaWare alteram a posição do vetor de exceções? Por que?
Na biblioteca TivaWare, a principal função responsável por alterar a posição do vetor de exceções é a `IntRegister()` (bem como sua contraparte, `IntUnregister()`).

O motivo para essa alteração é uma limitação física da memória: por padrão, a Tabela de Vetores original reside na memória Flash (`0x00000000`), que é uma memória de apenas leitura (*Read-Only*) durante a execução normal do programa. Quando o programador utiliza a função `IntRegister()` para associar dinamicamente uma nova rotina de interrupção (um novo handler) a um periférico em tempo de execução, o sistema precisa gravar o endereço dessa nova função na tabela.

Como é impossível sobrescrever a Flash "on the fly", a função `IntRegister()` realiza o seguinte procedimento: 
1. Ela aloca um espaço na memória RAM.
2. Copia toda a Tabela de Vetores original da Flash para essa nova área na RAM (que permite leitura e escrita).
3. Altera o registrador VTOR para apontar para esse novo endereço base (iniciando em `0x20...`).
4. Somente então, insere o endereço do novo handler de interrupção no vetor correspondente.
## Análise dos Registradores do Núcleo (Core Registers)

### Qual o valor corrente do PC e o respectivo significado?
O **PC** (mapeado como registrador **R15**) é um registrador que armazena um endereço de memória, o correspondente ao da próxima instrução. No momento inicial da depuração (logo após o reset), o valor corrente do PC é `0x000002FC`.

![Program Counter](imagens/img08.png)  

Esse valor carrega dois significados técnicos importantes:
1. **Localização:** Como o endereço começa com `0x00...`, ele indica que o processador está buscando as instruções diretamente na memória Flash (não-volátil).
2. **Execução:** Ele aponta exatamente para o endereço de memória onde está alocada a primeira instrução da rotina `Reset_Handler`. A seta de execução do Keil acompanha perfeitamente este valor.

### Qual o valor corrente do registrador CONTROL e o que isto significa?
O registrador **CONTROL** gerencia o nível de privilégio do processador, a seleção do ponteiro de pilha ativo e o estado do contexto do coprocessador matemático. O valor corrente do registrador logo após o reset é `0x00`. 

![CONTROL Register](imagens/img09.png)  

**Análise dos campos (bits):**
* **Bit 0 (nPRIV) = 0:** Indica que o núcleo está operando no **Modo Privilegiado** (*Privileged mode*). O código em execução (`Reset_Handler`) tem acesso total e irrestrito a todos os recursos e memórias.
* **Bit 1 (SPSEL) = 0:** Define que o sistema está utilizando o **MSP** (*Main Stack Pointer*) para as operações de empilhamento, e não o PSP.
* **Bit 2 (FPCA) = 0:** Refere-se à ativação do contexto de Ponto Flutuante (**FPU**). Estando zerado, indica que nenhuma instrução de ponto flutuante foi executada ainda.

### Qual o valor corrente do registrador xPSR e o que isto significa?
O registrador **xPSR** (*Program Status Register*) é a união de três registradores de status internos (APSR, IPSR e EPSR). No instante inicial, o seu valor corrente é `0x01000000`.

![xPSR register](imagens/img10.png)  

**Significado dos campos internos:**
* **Flags da ULA (N, Z, C, V, Q):** Estão todos em `0`. Nenhuma operação matemática ou lógica foi realizada para acionar as flags de Negativo, Zero, Carry, Overflow ou Saturação.
* **Bit T (Thumb State - Bit 24):** Este bit está setado em `1`, o que é obrigatório para a família Cortex-M. Ele indica que o núcleo está operando no conjunto de instruções **Thumb**. Se este bit for a zero, o processador entra em falha (*HardFault*).
* **Campo ISR_NUMBER (IPSR):** Apresenta valor nulo (zerado), significando que o processador encontra-se em modo **Thread** (execução de código normal) e nenhuma exceção está sendo atendida.

### Quem está em uso, o MSP ou o PSP? Qual seu valor e para onde aponta?
O ponteiro de pilha ativo no momento inicial é o **MSP** (*Main Stack Pointer*). Esta configuração é validada pelo bit **SPSEL** do registrador **CONTROL**, que se encontra em nível lógico zero.

**Análise do registrador R13 (SP):**
* **Valor corrente:** `0x20000278`.
* **Localização:** O prefixo `0x20...` comprova que este endereço aponta para a memória **SRAM** (volátil). 

Isso é uma exigência arquitetural, pois a pilha armazena o contexto dinâmico do software (variáveis locais, parâmetros e retornos de interrupções) e necessita de uma área de memória com permissões de leitura e escrita contínuas.

![Inspeção do registrador SP (13)](imagens/img11.png)  