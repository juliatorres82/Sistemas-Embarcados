# Relatório do Lab 4 - Parte A
**Disciplina de Sistemas Embarcados – Prof. Douglas Renaux**

**Autores:** André Astrigi Augustin e Julia Mariano Torres da Silva  
**Versão:** 10-Abril-2026

---

## Introdução
O objetivo principal deste laboratório foi aprendermos a interagir com periféricos integrados ao microcontrolador Cortex-M utilizando as placas Tiva e BoosterPack (de expansão). Como alguns dos principais periféricos cujo entendimento foi necessário para o desenvolvimento deste laboratório, tivemos: os ADCs da Tiva (periféricos que fazem a conversão de sinais analógicos – como o movimento do Joystick – em digitais – bits com os quais o processador consegue trabalhar) e a comunicação serial UART.

## Planejamento das fases do processo de desenvolvimento
Nosso planejamento consistiu em: 
1. Leitura da proposta da parte A do laboratório. Posicionamento correto do BoosterPack com a Tiva.
2. Leitura do Datasheet do Joystick para entendermos como controlar as partes que utilizamos:

   ![imagem1](images/img01.png)

3. Mapeamento dos pinos da Tiva conectados ao BoosterPack:
   * “selection” do Joystick: J1.5 => conectado ao pino PC6 da Tiva
   * “Hor(x)” do Joystick: J1.2 => conectado ao pino PE4 da Tiva (pelo manual da Tiva, o PE4 está conectado ao ADC pelo Canal 9 (CH9)
   * “selection” do Joystick: J1.5 => conectado ao pino PC6 da Tiva (pelo manual da Tiva, o PE4 está conectado ao ADC pelo Canal 0 (CH0)
   
   ![imagem1](images/img02.png)

   **Leds:**
   * AZUL : J4.37 do Joystick => conectado ao pino PG0 da Tiva
   * VERDE : J4.38 do Joystick => conectado ao pino PF3 da Tiva
   * VERMELHO: J4.39do Joystick => conectado ao pino PF2 da Tiva

4. Construção do pseudocódigo que incluiu:
   * Leitura PERIÓDICA do movimento do Joystick (pelos eixos X e Y) via polling (depois setada para a cada intervalo de 200 ms)
   * Leitura do botão do Joystick a cada “fase final” do polling;
   * Saída, via UART, da leitura do Joystick
   * conversão dos valores captados em cores diferentes do led.

5. Testes, debug e escrita do código final, que incluiu:
   * Inicializações de hardware necessárias (Joystick, UART (com as especificações 115.200 bps, 8N1) e LEDS) e configuração do SysTick.
   * Configuração do ADC para amostrar os valores de cada eixo, x e y, do Joystick.

## Definição do problema a ser resolvido
O problema consistia em fazer a leitura da posição do Joystick (ou pressionamento), processá-la e enviar um sinal alto para o led RGB correspondente àquela posição acender. 

## Especificação da solução
A solução foi projetada baseada em requisitos funcionais (o que o sistema deve fazer) e restrições de projeto (como o desenvolvimento deve ser conduzido).

### Requisitos funcionais:
* Ler entradas analógicas (horizontal e vertical) e digital (botão) do Joystick.
* Transmitir os dados formatados via serial (UART0, 115.200 bps, 8 data bits, sem paridade, 1 stop bit) a cada intervalo estrito de 200 milissegundos.
* Acionar as cores do LED RGB de forma correspondente à posição atual do Joystick.

### Características Não Funcionais e Restrições:
* Conexão física obrigatória na interface "BoosterPack 1" da placa Tiva, respeitando o alinhamento do pino 1.
* Proibição do uso da função IntRegister() do TivaWare.
* Organização do repositório em pastas distintas para códigos próprios (Lab4a, Lab4b) e arquivos de terceiros (TivaWare/Drivers).

## Estudo da plataforma de HW 
### LED RGB: como é a conexão entre Cortex-M e o LED RGB?
A conexão entre o processador Cortex-M e o LED RGB baseia-se na integração entre a arquitetura lógica do microcontrolador e o circuito elétrico da placa. Internamente, o núcleo do processador (CPU) executa as instruções do software e se comunica por meio de barramentos de dados com o periférico GPIO (General-Purpose Input/Output). Quando o código em C comanda o acionamento de um LED, a CPU altera os registradores correspondentes dentro do módulo GPIO. Esse módulo, por sua vez, é o responsável por traduzir a instrução digital em um nível de tensão elétrica real no pino físico de saída do chip.

### Joystick: como é a conexão entre Cortex-M e o Joystick?
Para o rastreamento dos movimentos (eixos X e Y), a conexão com o Cortex-M é de natureza analógica. Os terminais externos de cada potenciômetro são conectados à alimentação da placa e ao ground. O terminal central (conhecido como cursor) de cada potenciômetro é roteado fisicamente para pinos específicos do microcontrolador que possuem a função de hardware de Conversor Analógico-Digital (ADC). Conforme a alavanca é movida, a resistência interna dos potenciômetros se altera, fazendo com que a tensão elétrica enviada para os pinos do chip varie de forma contínua entre 0V e 3,3V. O módulo ADC do cortex-M realiza a amostragem dessa tensão elétrica e a converte para um número digital de resolução específica, permitindo que o software saiba a coordenada exata da inclinação essa leitura analógica ocorre nos pinos PE4 e PE3.

### Quais sinais do processador se conectam a quais sinais da BoosterPack quando esta está inserida na posição BoosterPack 1?
* “selection” do Joystick: J1.5 => conectado ao pino PC6 da Tiva
* “Hor(x)” do Joystick: J1.2 => conectado ao pino PE4 da Tiva (pelo manual da Tiva, o PE4 está conectado ao ADC pelo Canal 9 (CH9)
* “selection” do Joystick: J1.5 => conectado ao pino PC6 da Tiva (pelo manual da Tiva, o PE4 está conectado ao ADC pelo Canal 0 (CH0)
* AZUL : J4.37 do Joystick => conectado ao pino PG0 da Tiva
* VERDE : J4.38 do Joystick => conectado ao pino PF3 da Tiva
* VERMELHO: J4.39do Joystick => conectado ao pino PF2 da Tiva

### Quais pinos do processador são usados para cada interface e como devem ser configurados para correta operação dos periféricos em uso neste projeto?

**1. Interface do Joystick (Sinais Analógicos e Digitais)**
O joystick opera simultaneamente com sinais analógicos, provenientes dos potenciômetros dos eixos, e um sinal digital, proveniente da chave tátil mecânica da alavanca.
* **Eixos X e Y (Leitura Analógica):**
  * Pinos Utilizados: O Eixo X está mapeado no pino PE4 (Canal 9 do Conversor Analógico-Digital - ADC0), e o Eixo Y no pino PE3 (Canal 0 do ADC0).
  * Procedimento de Configuração: O clock do módulo correspondente (Porta E) e do periférico ADC0 deve ser habilitado. A funcionalidade digital padrão dos pinos PE3 e PE4 deve ser desabilitada, configurando-os estritamente para operação analógica. Em seguida, configura-se o sequenciador de amostras do ADC (como o Sequenciador 1) para ser disparado via software pelo processador (Processor Trigger). Por fim, os canais 9 e 0 são associados aos passos do sequenciador, que é então habilitado para a aquisição dos dados.
* **Botão de Seleção - SEL (Leitura Digital):**
  * Pino Utilizado: O botão está alocado no pino PC6.
  * Procedimento de Configuração: Após a habilitação do clock da Porta C, o pino PC6 é configurado como uma Entrada Digital (GPIO Input). É estritamente necessário habilitar o resistor de elevação interno (Pull-Up) neste pino. Como o acionamento mecânico do botão conecta o terminal ao terra (GND), o pull-up garante uma leitura estável de nível lógico alto ('1') enquanto o botão permanece em repouso, prevenindo flutuações.

**2. Interface do LED RGB (Acionamento Digital)**
O controle luminoso do LED RGB ocorre por meio do acionamento digital individual de seus três canais de cor.
* Pinos Utilizados: Canal Vermelho no pino PF2, Canal Verde no pino PF3 e Canal Azul no pino PG0.
* Procedimento de Configuração: Habilita-se o clock das Portas F e G, aguardando a estabilização do barramento. Os três pinos são então configurados como Saídas Digitais genéricas (GPIO Output). Para assegurar um estado inicial conhecido e evitar acionamentos indesejados durante a inicialização, escreve-se o nível lógico baixo ('0') nos referidos registradores, garantindo que o componente inicie com todos os canais apagados. Para o monitoramento contínuo das variáveis do joystick, utiliza-se a interface de comunicação serial conectada ao terminal de depuração.
* Pinos Utilizados para UART: Recepção (RX) no pino PA0 e Transmissão (TX) no pino PA1, ambos correspondentes ao módulo UART0.
* Procedimento de Configuração UART: Ativa-se o clock da Porta A e do periférico UART0. Configura-se o multiplexador de hardware dos pinos PA0 e PA1 para transferir o controle da função GPIO para a função dedicada de comunicação assíncrona. Por fim, inicializa-se o módulo UART0 com os parâmetros apropriados, estabelecendo a taxa de transmissão (Baud Rate) em 115200 bps com base na frequência de clock do sistema.

![diagrama](images/img03.png)

## Estudo da plataforma de SW
As funções do TivaWare que foram usadas na implementação da solução incluem:
* **Inicialização:** SysCtlClockFreqSet (para configurar a frequência da CPU) e SysCtlPeripheralEnable (necessária para ligar o clock de cada periférico antes de configurá-lo).
* **GPIO:** GPIOPinTypeGPIOInput, GPIOPinTypeGPIOOutput, GPIOPadConfigSet (para pull-up do botão), GPIOPinWrite e GPIOPinRead.
* **Entradas Analógicas (ADC):** ADCSequenceConfigure, ADCSequenceStepConfigure, ADCSequenceEnable, e ADCProcessorTrigger.
* **Comunicação Serial (UART):** GPIOPinConfigure (para mapear RX/TX), GPIOPinTypeUART, UARTConfigSetExpClk (para setar baud rate e 8N1) e UARTprintf.

## Projeto (design) da solução
A arquitetura do software seguiu uma abordagem orientada a interrupções para garantir o determinismo dos 200ms, evitando atrasos que ocorreriam em um loop bloqueante com funções de delay.
* **Rotina principal (main):** Executa a inicialização de todos os hardwares e permanece em um loop ocioso ou em Sleep Mode aguardando requisições.
* **ISR do timer (200ms):** A cada estouro do timer, essa interrupção dispara a conversão do ADC (para ler X e Y), lê o pino digital do botão, aciona as lógicas de acendimento do pino do LED RGB e formata os dados enviando-os caractere por caractere via UART.

## Configuração do projeto na IDE (Keil uVision)
Configurações críticas no Keil:
* **Target:** Seleção do processador TM4C1294NCPDT.
* **C/C++:** Definição de níveis de otimização (-Oz para tamanho ou -O0 para debug).
* **Asm:** Configuração do arquivo .s para utilizar o armasm (Arm Syntax), garantindo que diretivas como PRESERVE8 e AREA fossem interpretadas corretamente.
* **Debug:** Seleção do driver Stellaris ICDI para comunicação com a placa.

## Teste e depuração
Para os testes, demos load do código na placa e testamos as saídas para cada uma das movimentações do Joystick, verificando se batiam tanto as saídas (printadas via UART) quanto as cores do led.