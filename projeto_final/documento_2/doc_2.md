
# Documentação de Projeto – Parte 2 : Design, Estudo da Plataforma

Projeto: Osciloscópio Digital


Autores:	André Astrigi Augustin e Julia Mariano Torres da Silva


# Parte 2a - Design:

## Introdução:

Este documento constitui a Parte 2 da documentação do projeto do Osciloscópio Digital , englobando as fases de Design e Estudo da Plataforma. O objetivo principal desta etapa é projetar a arquitetura da solução, tanto em nível funcional quanto físico, detalhando como o sistema será implementado na plataforma estipulada (microcontrolador Tiva, BoosterPack e RTOS ThreadX).


O presente trabalho dá continuidade e baseia-se diretamente na "Documentação de Projeto - Parte 1", que definiu o Conceito de Operação (CONOPS), o Domínio do Problema e a Especificação de Requisitos. Sendo assim, todas as decisões de arquitetura de hardware, estruturação de software (threads, ISRs) e desenho da Interface Homem-Máquina (IHM) propostas neste documento visam satisfazer rigorosamente às necessidades previamente documentadas. Isso inclui as restrições metrológicas, como a leitura de sinais analógicos de 0V a 3V em frequências de até 2 kHz , e os requisitos de usabilidade, como a navegação em menu e a plotagem gráfica nos modos contínuo e single-shot.


## Arquitetura Funcional
A arquitetura funcional do osciloscópio digital descreve as operações lógicas necessárias para transformar o fenômeno elétrico em informações visuais, abstraindo as implementações físicas de hardware e software. Conforme ilustrado no diagrama, o sistema interage com dois atores externos: o circuito gerador do sinal e o usuário. 


![img1](images/imagem1.png)


Internamente, as responsabilidades lógicas do sistema são divididas em três grandes blocos:
- Aquisição: Responsável por receber o sinal analógico contínuo do meio externo e realizar a discretização (amostragem e quantização). Esta função converte a grandeza física limitante de 0V a 3V em dados numéricos digitais puros.
- Processamento e Controle: Atua como o núcleo decisório do sistema. Recebe as amostras digitais brutas e aplica os algoritmos matemáticos de enquadramento (escalas horizontal e vertical) e a lógica de sincronismo (avaliação de cruzamento de nível e direção da borda de trigger). Também é a função que orquestra a taxa temporal em que as amostras são coletadas.
- Visualização: Gerencia a comunicação bidirecional com o operador. Recebe os comandos físicos de navegação para atualizar os parâmetros de controle e converte os dados já processados em matrizes visuais. É a função que renderiza ativamente o oscilograma contínuo, single-shot e o menu de sobreposição na interface.

## Arquitetura Física (Arquitetura da Solução)


A arquitetura física do Osciloscópio Digital foi planejada para garantir o desacoplamento entre as operações críticas de tempo real e a interface com o usuário. Para isso, a solução estrutural foi decomposta em três níveis hierárquicos principais, ilustrados no diagrama a seguir:


![img2](images/imagem2.png)

Camada de Hardware (Base): Representa os elementos físicos do microcontrolador Tiva C e do BoosterPack. Nela estão contidos os periféricos responsáveis pela interface direta com o mundo físico: o Conversor ADC (para leitura da tensão), o Timer de Hardware (para garantir o determinismo da taxa de amostragem), além do display LCD e dos botões/joystick de navegação.

Camada de Drivers e ISRs (Intermediária): Atua como a ponte de abstração entre o silício e o sistema operacional. É composta pelas bibliotecas de baixo nível (TivaWare) para configuração de registradores e pelas Rotinas de Serviço de Interrupção (ISRs do ADC e GPIO). As ISRs são responsáveis por capturar eventos de hardware em tempo mínimo e sinalizá-los para as camadas superiores

Camada de Aplicação e RTOS (Topo): Gerenciada pelo sistema operacional de tempo real ThreadX. É composta por duas threads com responsabilidades bem definidas: a Thread_Processamento (dedicada à busca do trigger e enquadramento matemático) e a Thread_IHM (dedicada à atualização da tela e gerenciamento de configurações). A comunicação entre o hardware e essas threads, bem como a proteção de recursos compartilhados (como os buffers de plotagem e a estrutura de configuração), é orquestrada por objetos IPC do RTOS, como Semáforos, Flags de Evento e Mutexes.



Diagrama detalhado:

![img3](images/imagem3.png)


O fluxo de dados no diagrama evidencia as requisições de controle fluindo de forma descendente (das threads para os drivers e hardware) e os eventos de resposta fluindo de forma ascendente (do hardware repassando as interrupções para o RTOS).


## Interface com o Usuário

O controle do sistema é realizado integralmente pelos botões e joystick disponíveis na placa BoosterPack, mapeados via GPIO da seguinte forma: 
- Push button 1 - controle de execução: alterna o estado de aquisição entre os modos de operação da tela de visualização. Funciona como um start/stop. No modo contínuo, congela a tela na amostra atual (estado hold/stop), permitindo a análise estática do sinal. Pressionar novamente retoma o modo contínuo (retorna varredura a cada 300 ms).

- Push button 2: realiza a alternância de modos do contexto da interface. Alterna a interface principal entre o "modo de visualização do sinal" (gráfico) e o "modo de configuração" (menu de parâmetros).

- Joystick: realiza a navegação e edição:
- - Eixo Y (vertical): Desloca o cursor de seleção para cima e para baixo na lista de parâmetros do menu.
- - Eixo X (horizontal): Altera o valor do parâmetro atualmente selecionado (ex: incrementa ou decrementa o nível de tensão do trigger).
- - Clique (select): Confirma a seleção de uma opção, alterando a cor do cursor para indicar que a opção foi selecionada.


Display 128x128 pixels: 

Para os elementos gráficos, utilizaremos a biblioteca MSP Graphics Library. 

Os componentes da tela de visualização da onda serão:
- barra de status superior (y = 0 px a 15 px): Faixa de 15 pixels de altura reservada para metadados em tempo real (se modo contínuo) ou do momento de pausa da onda (se stopped ou modo single shot).

- Canto esquerdo: estado atual ([RUN] ou [STOP]).

- Centro esquerda: indica se seleção foi da borda de subida ou descida.
- Centro direita e direita: escalas ativas em cada eixo (exemplo: 2ms/div e 1V/div).

- Área de plotagem (y = 16 a 127px): matriz de 128x112 pixels onde o sinal é desenhado. A coordenada y = 127 (base da tela) é mapeada para 0V.A coordenada y = 16 (topo da área de gráfico) é mapeada para a tensão máxima de referência (3 V).

- Uma grade pontilhada (grid) estática de fundo é desenhada para guiar a leitura visual das proporções.

- Marcador (com traçado de outra cor) no eixo do trigger.

![img4](images/imagem4.png)


Componentes da tela de menu:	

- Cabeçalho (y = 0 px a 15 px): Exibe o título centralizado --- MENU --- (com cor de fundo invertida para destaque).
- Corpo da lista (y = 16 px a 127 px ): Área destinada à lista de parâmetros editáveis. Cada linha de texto ocupa aproximadamente 14 pixels de altura, permitindo os 7 itens da lista visíveis simultaneamente; os itens serão: 
- ESCALAS: pensadas para sinais de 10 Hz - 10kHz (2kHz e 5 harmônico):
- - “Escala vertical”: variações possíveis de +-0.5V. Mínimo 0.5V, máximo 3V.
- - “Escala horizontal”: conjunto de valores possíveis: {200 us, 400 us, 600 us, 1 ms, 10 ms, 20 ms, 50 ms, 100 ms, 200 ms}.
- - “taxa de amostragem”: {20, 40, 60, 80, 100, 200, 500, 1k, 1.5k, 2k, 5k, 10k, 15k, 20k}.
- “Nível Trigger”: {Subida, Descida}.
- “Borda Trigger”: {0.5V, 1V, 1.5V, 2.0V, 2.5V, 3V}
- “Voltar”: se pressionado, retorna à tela de visualização da onda.
Cursor para facilitar a navegação do usuário: cursor que muda de coloração conforme o usuário SELECIONA uma opção (isto é, pressiona o JoysTick). 


![img5](images/imagem5.png)

![img6](images/imagem6.png)

Dinâmica de interação entre o usuário e o sistema:

Toda a interação do usuário é assíncrona e capturada via interrupção: cada tecla pressionada gera uma ISR que desencadeará numa rotina de tratamento específica, que pode ser tratada tanto pela thread IHM quanto pela thread de renderização.


## Mapeamento da Arquitetura Funcional à Arquitetura Física

O mapeamento entre as arquiteturas física e funcional estabelece a rastreabilidade de como os componentes de hardware e os periféricos do microcontrolador são utilizados para satisfazer os requisitos lógicos do sistema osciloscópio.
A tabela a seguir apresenta uma matriz em que as linhas representam os elementos da arquitetura física (hardware) e as colunas representam os blocos da arquitetura funcional (software/lógica). As células preenchidas indicam qual elemento físico é responsável pela execução ou suporte direto de cada funcionalidade.


| Componente | Aquisição e digitalização de sinais | Processamento de sinal (trigger e escalas) | Interface humano-máquina (controles) | Exibição gráfica (renderização) | Temporização e sincronismo do sistema |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **CPU (ARM Cortex M4)** | Executa driver ADC | Executa `thread_processamento` | Executa `thread_ihm` | Prepara (processa e envia) o buffer para renderizar no LCD | Gerencia o RTOS (mutex, flags, semáforos) |
| **ADC** | Conversão A/D do sinal de entrada | - | - | - | - |
| **Timer** | - | - | - | - | Dita cadência de amostragem (dispara a cada $1/f_{amostragem}$ segundos) e dita a cadência de escrita do display (disparado a cada 300 ms) |
| **GPIO** | - | - | Lê estado dos botões e do joystick | Envia os dados ao controlador do LCD | - |
| **Botões/Joystick (BoosterPack)** | - | - | Interação física do usuário | - | - |
| **Display LCD** | - | - | - | Apresentação visual (menu e painel de visualização de onda) | - |
| **Memória RAM** | Armazena vetor de amostras | Armazena variáveis de cálculo (coordenadas de cada amostra) | Armazena flags de evento (de 32 bits) | - | Armazena struct de configuração, mutex e semáforo |



Para justificar as decisões de projeto da matriz acima, detalha-se abaixo como a arquitetura de software (drivers, ISRs, threads e estruturas de dados) opera sobre a arquitetura física para realizar o mapeamento funcional:

- Aquisição e digitalização de sinais (ADC + Timer + RAM + CPU):
A arquitetura delega a captura de dados ao periférico ADC. O ritmo dessa conversão (taxa de amostragem) é governado estritamente por um timer de hardware para garantir determinismo no período de amostragem. Assim que a conversão finaliza, o hardware aciona a ISR do ADC. O papel da CPU aqui é mínimo e focado em eficiência: a ISR armazena a leitura no vetor de amostras alocado na memória RAM e imediatamente incrementa o semáforo do RTOS.

- Processamento de sinal (CPU + RAM):
A análise, transformação e processamento de dados amostrais ocorre na thread_processamento. Executada pela CPU, esta thread fica bloqueada aguardando o semáforo da ISR. Ao acordar, ela não acessa o hardware diretamente, mas sim o vetor de amostras na RAM. A thread aplica algoritmos matemáticos de busca pelo ponto de trigger (analisando borda e nível) para considerar o ponto a partir do qual o vetor de amostras será considerado e calcula o enquadramento do sinal considerando o ganho vertical e a base de tempo. Para garantir a integridade dos dados durante esses cálculos, a thread utiliza um mutex ao ler a struct de configuração.
- Interface humano-máquina e controles (GPIO + Botões/Joystick + CPU + RAM):
O mapeamento da IHM utiliza uma abordagem orientada a eventos para otimizar o tempo da CPU. As interações físicas do usuário com os botões e Joystick do BoosterPack geram interrupções de hardware via GPIO. Para evitar gargalos e não prender a CPU, a ISR dos botões é projetada para ser simples: ela realiza apenas o set de um bit específico na variável de flags de eventos (32 bits) localizada na RAM. O gerenciamento real das telas e a execução das rotinas de navegação são postergados para a thread_ihm, que roda no contexto do RTOS, permitindo que o sistema operacional lide com as prioridades.
- Exibição gráfica (CPU + GPIO + Display LCD):
A representação visual é de responsabilidade da thread_ihm. A CPU coleta os dados processados e formatados, e utiliza o driver do LCD (atuando sobre a GPIO) para escrever os pixels no Display LCD. O sistema garante que essa rotina de redesenho da tela seja disparada a cada 300 ms no modo de operação contínua.
Temporização e sincronismo do sistema (Timer + CPU + RAM)
Todo o controle de concorrência é gerenciado pelo núcleo do RTOS executado na CPU. A integridade do sistema é garantida pelo isolamento de recursos na RAM:
O mutex protege a struct de configuração (escala vertical/horizontal, trigger, etc.) contra condições de corrida (race conditions) entre a thread_processamento (que lê) e a thread_ihm (que escreve).

- O semáforo e as flags de evento fornecem o sincronismo temporal entre os eventos de hardware (término do ADC, aperto de botão) e o despertar das threads de software.


## Arquitetura do Hardware

O sistema é composto por uma placa de desenvolvimento baseada em um microcontrolador da família Tiva C Series (placa EK-TM4C1294XL) e um módulo de expansão (BoosterPack) que provê os periféricos de entrada e saída físicos. Embora o hardware seja restrito à plataforma fornecida, a arquitetura foi mapeada em alto nível para descrever os subsistemas efetivamente utilizados e como eles atendem aos requisitos de aquisição, processamento e exibição de sinais de até 10 kHz. A arquitetura física divide-se nos seguintes subsistemas:


**Unidade central de processamento e controle:**

O sistema é composto por uma placa de desenvolvimento baseada em um microcontrolador da família Tiva C Series (placa EK-TM4C1294XL) e um módulo de expansão (BoosterPack) que provê os periféricos de entrada e saída físicos. Embora o hardware seja restrito à plataforma fornecida, a arquitetura foi mapeada em alto nível para descrever os subsistemas efetivamente utilizados e como eles atendem aos requisitos de aquisição, processamento e exibição de sinais de até 10 kHz. A arquitetura física divide-se nos seguintes subsistemas:
Unidade central de processamento e controle
O núcleo do sistema é o microcontrolador ARM Cortex-M4, que possui capacidade de processamento suficiente para varrer os vetores de amostras em busca de condições de trigger (borda e nível) e realizar os cálculos de enquadramento (ganhos verticais e horizontais) sem introduzir atrasos perceptíveis na interface.

Além disso, a CPU também possui RAM estática (SRAM) para alocação dos buffers de amostras de sinal, stacks das threads de processamento e de IHM, além das estruturas de sincronismo (semáforos e mutexes).

**Subsistema de aquisição analógica:**

Este subsistema é o responsável por traduzir o mundo físico para o digital com precisão determinística, sendo composto por dois periféricos internos do microcontrolador trabalhando em conjunto: o conversor analógico digital (ADC) e o timer.O sistema é composto por uma placa de desenvolvimento baseada em um microcontrolador da família Tiva C Series (placa EK-TM4C1294XL) e um módulo de expansão (BoosterPack) que provê os periféricos de entrada e saída físicos. Embora o hardware seja restrito à plataforma fornecida, a arquitetura foi mapeada em alto nível para descrever os subsistemas efetivamente utilizados e como eles atendem aos requisitos de aquisição, processamento e exibição de sinais de até 10 kHz. A arquitetura física divide-se nos seguintes subsistemas:
Unidade central de processamento e controle
O núcleo do sistema é o microcontrolador ARM Cortex-M4, que possui capacidade de processamento suficiente para varrer os vetores de amostras em busca de condições de trigger (borda e nível) e realizar os cálculos de enquadramento (ganhos verticais e horizontais) sem introduzir atrasos perceptíveis na interface.
Além disso, a CPU também possui RAM estática (SRAM) para alocação dos buffers de amostras de sinal, stacks das threads de processamento e de IHM, além das estruturas de sincronismo (semáforos e mutexes).

**Subsistema de aquisição analógica:**

Este subsistema é o responsável por traduzir o mundo físico para o digital com precisão determinística, sendo composto por dois periféricos internos do microcontrolador trabalhando em conjunto: o conversor analógico digital (ADC) e o timer.

O conversor analógico digital é utilizado para amostrar o sinal de entrada. Ele será configurado para operar em uma taxa de amostragem capaz de atender ao Teorema de Nyquist (fator de oversampling adequado para reconstrução visual de sinais, em que a frequência de amostragem precisa ser no mínimo o dobro da frequência do sinal de entrada). O conversor opera com uma resolução de 12 bits, garantindo granularidade suficiente para as escalas verticais de tensão na tela: o mapeamento da tensão é proporcional à tensão de referência, sendo dado por V_{in}/V_{ref} $\times$ 4095.


Já o timer do hardware será utilizado para gerar interrupções que despertem tarefas periódicas, como o período de amostragem (constante, de 300 ms), bem como para ditar a cadência de conversões analógico digitais (sendo, então, setado para gerar interrupções a cada 1 $\div$ f_{amostragem} segundos. 

**Subsistema de interface homem-máquina:**


Localizado fisicamente no módulo de expansão (BoosterPack), este subsistema centraliza toda a interação do usuário com o instrumento. Ele é dividido em dois blocos operacionais:

- Módulo de exibição (Display LCD TFT): Uma tela colorida com interface de comunicação serial utilizada para renderizar tanto o traçado da forma de onda (área de plotagem gráfica) quanto os menus de configuração do sistema (escala de tempo, escala de tensão, nível de trigger). A atualização de tela é cadenciada por software para ocorrer a cada 300 ms.

- Módulo de entrada (botões e Joystick): Composto por botões de ação (táteis) e um joystick direcional. Os botões estão conectados a pinos de GPIO configurados para gerar interrupções de hardware (borda de descida/subida). Essas entradas físicas são os gatilhos para a navegação dos menus e alteração da estrutura de configuração do osciloscópio. O eixo do joystick, quando analógico, utiliza canais secundários do ADC; quando digital, compartilha a matriz de GPIOs.

**Gerenciamento de energia e barramentos**

Todo o hardware é alimentado através da conexão USB da placa base, que converte a tensão de 5V para os 3.3V nominais operacionais do microcontrolador e do BoosterPack. A comunicação entre o microcontrolador e o BoosterPack ocorre de forma transparente através de barramentos internos da placa e pinos de expansão padronizados, minimizando a necessidade de roteamento de hardware externo.


### Estruturas de Dados e Variáveis Globais

Para garantir o isolamento das informações e o controle seguro de concorrência pelo RTOS ThreadX, o armazenamento de dados do sistema foi particionado em buffers independentes para aquisição e exibição, além de uma estrutura unificada para as configurações do usuário.

**Estrutura de Configuração (Struct_Config):**

Esta estrutura global armazena o estado atual da interface e os parâmetros operacionais do osciloscópio. Por ser acessada concorrentemente pela Thread_IHM (escrita/leitura) e pela Thread_Processamento (leitura), ela é protegida por um Mutex (Mutex_Config).

A estrutura é composta pelas seguintes variáveis baseadas nas opções do menu:  
- 7.1escala_vertical: Variável em ponto flutuante (ou enumeração) definindo o ganho (ex: 0.5V a 3.0V).
- escala_horizontal: Enumeração mapeando a base de tempo (ex: 200 µs a 200 ms).
- taxa_amostragem: Inteiro de 32 bits definindo a frequência do Timer (ex: 20 Hz a 20 kHz).
- nivel_trigger: Variável em ponto flutuante (ex: 0.5V a 3.0V) para o limiar de disparo.
- borda_trigger: Enumeração booleana (0 para Descida, 1 para Subida).
- modo_operacao: Enumeração indicando o estado geral (0 = RUN/Contínuo, 1 = STOP/Hold, 2 = SINGLE_SHOT).  

**Buffer de Aquisição (Buffer_ADC)**

Consiste em um vetor alocado estaticamente na SRAM, projetado para atuar como um buffer circular.

- Tipo de dado: uint16_t (pois o ADC do Tiva C possui resolução de 12 bits, necessitando de 2 bytes por amostra).

- Dimensionamento: O tamanho do vetor é definido para reter amostras suficientes que garantam a varredura da tela inteira, mesmo na escala horizontal mais compressiva. Por padrão, define-se um buffer de 2048 posições para permitir a visualização de ciclos completos de frequências mais baixas sem sobrescrever os dados em processamento.

**Buffer de Plotagem (Buffer_Plotagem)**

É o vetor de memória compartilhada que contém o quadro final estabilizado e formatado para a tela, sendo protegido pelo Mutex_Plotagem.
- Tipo de Dado: uint8_t (valores inteiros de 8 bits, já que a coordenada y máxima do display se limita a 127).  

- Dimensionamento: O vetor possui exatas 128 posições, correspondendo à largura física em pixels do display do BoosterPack. Cada índice do vetor representa a coordenada x (tempo), e o valor contido no índice representa a coordenada y (tensão já mapeada para a área gráfica de y=16 até y=127).


![img7](images/imagem7.png)


Neste diagrama, detalhamos o motor matemático do osciloscópio; o fluxo demonstra que a thread prioriza a economia de processamento, permanecendo em estado de suspensão (blocked) até que um lote de conversões analógicas justifique seu despertar via semáforo. O diagrama evidencia o rigor no tratamento de seções críticas: a tarefa adquire o Mutex_Config pelo tempo mínimo necessário apenas para a leitura dos parâmetros de escala, liberando-o antes de executar a varredura pesada do buffer em busca do ponto de trigger. Após aplicar os ganhos verticais e a decimação, o fluxo é concluído com a aquisição do Mutex_Plotagem, garantindo que a transcrição das coordenadas formatadas para a memória de vídeo ocorra sem riscos de corrupção de dados.


![img8](images/imagem8.png)

Este segundo diagrama ilustra o comportamento da interface de usuário, modelada como uma Máquina de Estados Finitos (FSM) que reage a estímulos mistos. O núcleo desta arquitetura é a espera por flags de evento associada a um timeout absoluto de 300 milissegundos. Esta decisão de design permite uma ramificação condicional eficiente:
Em caso de evento de hardware: a thread acorda instantaneamente para processar a navegação do usuário, alterando o estado da interface (menu ou de visualização de onda) ou aplicando novas configurações globais. Destaca-se no fluxo a capacidade da thread de atuar na malha de controle do hardware, reconfigurando diretamente os registradores do Timer de amostragem quando a escala de tempo é alterada.


Em caso de esgotamento de tempo (timeout): o fluxo assume sua função periódica de renderização gráfica. Dependendo do estado atual da FSM, a tarefa solicita os recursos protegidos apropriados e envia a matriz de pixels correspondente (interface ou onda capturada) via barramento para o display LCD, garantindo que a taxa de atualização exigida pelos requisitos do sistema seja estritamente cumprida.


Diagrama de Estados

A especificação detalhada dos estados lógicos, eventos de gatilho e ações associadas que guiam a execução da FSM da interface é apresentada a seguir:

![img9](images/imagem9.png)


Especificação dos Estados:
- Visualização-Run: Estado ativo durante a amostragem contínua do sinal. Neste estado, o sistema solicita acesso exclusivo ao Buffer_Plotagem via Mutex_Plotagem, lê o vetor de pontos processados pela Thread_Processamento e invoca as funções da biblioteca gráfica para renderizar o oscilograma a cada 300 ms.

- Visualização-Stop: Estado de retenção de dados (Hold). A thread cessa o redesenho periódico da forma de onda, mantendo estático o último quadro copiado do buffer antes do congelamento.

- Menu-Navegação: Estado ativo quando a tela de parâmetros sobrepõe a área gráfica. O sistema monitora o deslocamento do cursor na vertical. As variáveis internas de controle de posicionamento de tela são modificadas localmente sem alterar os parâmetros de hardware do sistema.

- Menu-Edição: Estado em que um parâmetro específico foi isolado para modificação. O sistema restringe a atuação do joystick ao eixo horizontal, aplicando limites máximos e mínimos específicos para cada tipo de grandeza (Volts, segundos ou Hertz) para evitar overflow ou configurações inválidas de registradores.

Matriz de transições e gatilhos assíncronos:

- As transições de estado são estritamente orientadas a eventos e disparadas pelas rotinas de interrupção de GPIO, que notificam a thread através do objeto Flags_Botoes do RTOS:

- Transição Visualização-Run ↔ Visualização-Stop: Disparada pelo evento assíncrono do Push button 1. A ISR de GPIO realiza o set do bit correspondente e a thread altera o campo modo_operacao da Struct_Config.

- Transição Visualização → Menu-Navegação: Ocorre a partir de qualquer estado de visualização (Run ou Stop) quando o bit do Push button 2 é detectado. O sistema executa a limpeza completa da matriz de pixels (display clear) antes de desenhar as strings de texto da interface do menu para evitar artefatos visuais.

- Transição Menu-Navegação ↔ Menu-Edição: O gatilho é a pressão mecânica do Joystick (evento select). Na transição de entrada para a edição, o sistema altera a cor do cursor de seleção. Na transição de retorno para a navegação, os novos valores numéricos configurados são validados e gravados de forma segura na Struct_Config, após a obtenção bem-sucedida do Mutex_Config.

- Transição de Saída do Menu: Ocorre ao selecionar a opção lógica "Voltar" ou pressionar o Push button 2. O sistema avalia o estado anterior retido na variável modo_operacao para restaurar o grid de fundo e a rotina correspondente de plotagem.


**Planejamento de escalonamento**:


O sistema exige um controle temporal determinístico para garantir que as aquisições de sinal ocorram sem jitter e que a interface gráfica obedeça ao tempo de atualização especificado de 300 ms. Para atingir esses requisitos, o planejamento de escalonamento foi desenhado com uma abordagem híbrida, combinando o controlador de interrupções vetorizadas aninhadas (NVIC) do ARM Cortex-M4 para os eventos de hardware, e um escalonador preemptivo baseado em prioridades provido pelo ThreadX RTOS para as tarefas de software:

**MAPEAMENTO DE PRIORIDADES DE HARDWARE**:

ISR do Timer/ADC (prioridade MÁXIMA de hardware): recebe o nível mais alto de prioridade no NVIC. Sinais de até 10 kHz exigem um determinismo estrito na amostragem, já que qualquer atraso na leitura do conversor corromperia a fidelidade e o espaçamento temporal da forma de onda. Ao finalizar a conversão, esta ISR executa sua rotina de salvar no buffer e postar o semáforo de forma atômica, preemptando qualquer outro evento.
ISR de botões/joystick via GPIO (prioridade secundária de hardware): recebe uma prioridade menor que o ADC. O acionamento de um botão pelo usuário é um evento mecanicamente lento e que passa por técnicas de debounce. Se o usuário pressionar um botão no exato nanossegundo em que o ADC concluir uma amostragem, a ISR do ADC será atendida primeiro, atrasando a leitura do botão em apenas alguns ciclos de máquina, o que não será perceptível ao usuário.

**MAPEAMENTO DE PRIORIDADES DE SOFTWARE**:

As tarefas gerenciadas pelo sistema operacional utilizam escalonamento preemptivo rigoroso. Definindo como maior prioridade as das tarefas setadas com os menores números, o mapeamento foi definido da seguinte maneira:

- Thread_Processing (prioridade RTOS ALTA - nível 5): é a tarefa crítica de software. Sua principal missão é esvaziar o Buffer_ADC (consumindo o semáforo) e calcular os pontos de trigger e enquadramento de tela. Ela precisa de uma prioridade elevada para garantir que processe o lote de amostras atual ANTES que as próximas interrupções do ADC preencham novamente a memória, evitando o transbordamento do buffer e a perda de dados.

- Thread_IHM (Prioridade RTOS baixa - nível 10): responsável por enviar os comandos de renderização via barramento SPI para o display LCD e gerenciar os estados de menu. Atrasos na ordem de milissegundos não afetam a usabilidade. Quando o timeout de 300 ms expira, ela inicia a rotina de redesenho, porém pode e deve ser preemptada a qualquer momento pela Thread_Processing se novos blocos de dados precisarem de cálculo urgente.


**TRATAMENTO DE ANOMALIAS DE ESCALONAMENTO (INVERSÃO DE PRIORIDADE)**:

A arquitetura proposta introduz compartilhamento de recursos entre tarefas de prioridades distintas: tanto a Thread_Processing quanto a Thread_IHM precisam acessar a Struct_Config e o Buffer_Plotagem, recursos protegidos por exclusão mútua (Mutex_Config e Mutex_Plotagem).

Essa configuração gera o risco de **inversão de prrioridade** , onde a thread de alta prioridade ficaria bloqueada indefinidamente aguardando a thread de baixa prioridade liberar o mutex, paralisando o núcleo de cálculo do osciloscópio.

Para evitar esse cenário, os mutexes utilizados serão instanciados ativando obrigatoriamente a opção de herança de prioridade. Assim, se a Thread_IHM (prioridade baixa) estiver segurando o Mutex_Config para atualizar a escala do display e a Thread_Processing (prioridade alta) acordar precisando ler esse mesmo mutex, o escalonador elevará dinamicamente a prioridade da Thread_IHM para o nível mais alto. Isso garante que a tarefa de IHM receba tempo de CPU ininterrupto para terminar de escrever na struct, libere o Mutex o mais rápido possível, e retorne imediatamente à sua prioridade baixa original, devolvendo o controle e a segurança temporal ao processamento matemático.


# PARTE 2B - Estudo da Plataforma

## Seção 1. Microcontrolador (ARM Cortex M4)

A plataforma de hardware adotada para o desenvolvimento do osciloscópio digital é baseada em um microcontrolador da família Tiva™ C Series, cujo núcleo é o processador ARM Cortex M4. Este componente atua como a Unidade Central de Processamento do sistema, fornecendo a capacidade computacional, a infraestrutura de memória e o controle de interrupções necessários para a execução do Sistema Operacional de Tempo Real (RTOS) e das lógicas de aquisição de sinal.

As características arquiteturais do Cortex-M4F que viabilizam e fundamentam a solução projetada dividem-se nos seguintes aspectos principais:

### Arquitetura de Processamento e FPU

O núcleo Cortex-M4F opera com uma arquitetura RISC de 32 bits baseada no modelo Harvard modificado, possuindo barramentos independentes para a busca de instruções e o acesso a dados. O processador executa o conjunto de instruções Thumb-2, que garante uma alta densidade de código e eficiência de execução. Um diferencial crucial desta plataforma para o projeto do osciloscópio é a presença da Unidade de Ponto Flutuante (FPU - Floating-Point Unit) nativa em hardware (indicada pelo sufixo "F"). A FPU permite que os cálculos matemáticos aplicados na Thread_Processing (como o escalonamento vertical em Volts por divisão e a decimação de tempo) sejam executados em poucos ciclos de clock, evitando o estrangulamento da CPU durante o processamento de sinais de até 10 kHz.

### Controlador de interrupções vetorizadas aninhadas (NVIC):

O gerenciamento de eventos assíncronos é realizado pelo NVIC, um periférico fortemente acoplado ao núcleo do processador. O NVIC suporta interrupções determinísticas com baixíssima latência (utilizando técnicas como o tail-chaining, que reduz o overhead ao transitar entre duas interrupções pendentes). Na arquitetura do osciloscópio, o NVIC é a base estrutural que permite atribuir a prioridade máxima de hardware à ISR do ADC e a prioridade secundária à ISR dos botões, garantindo que a captura de amostras nunca sofra preempção de eventos menos críticos.

### Gerenciamento de memória (flash e sram):
Memória Flash: Utilizada para armazenar o firmware compilado, compreendendo o núcleo do RTOS ThreadX, as bibliotecas de drivers (TivaWare) e o código da aplicação do osciloscópio.

Memória SRAM: A SRAM (tipicamente de 32 KB na série Tiva C educacional) é o recurso mais crítico do sistema. Ela suporta diretamente a arquitetura de software projetada, alocando as pilhas (stacks) individuais para a Thread_Processing e Thread_IHM, o espaço para as estruturas de controle do RTOS (Mutexes e Semáforos) e, fundamentalmente, as matrizes de dados: o Buffer_ADC (configurado como Ring Buffer) e o Buffer_Plotagem. O limite físico da SRAM define diretamente a janela máxima de tempo que o osciloscópio consegue capturar nas escalas mais lentas sem sobrescrever dados.

### Sistema de temporização e clock:

O núcleo é governado por um sistema de controle de clock flexível. A plataforma utiliza um oscilador principal (Main Oscillator - MOSC) acoplado a uma malha de captura de fase (PLL =Phase-Locked Loop) interna, permitindo que a CPU opere na sua frequência máxima nominal de até 80 MHz. Esta alta frequência operacional garante margem de processamento para que a interface gráfica (IHM) seja atualizada a cada 300 ms via SPI, sem comprometer os prazos estritos (deadlines) impostos pela rotina de processamento das amostras analógicas.


## Seção 2: Periféricos internos

Os periféricos internos do microcontrolador Tiva C Series formam a ponte crítica entre o domínio físico (sinais analógicos e interações do usuário) e o domínio lógico (processamento digital na CPU). Para a implementação do osciloscópio, o projeto faz uso extensivo de três módulos de hardware embutidos no silício, configurados para operar com máxima autonomia e mínima intervenção de software.

### Conversor analógico digital (ADC):

O módulo ADC nativo do microcontrolador é o coração do front-end digital do instrumento. Suas características técnicas ditam diretamente a qualidade da forma de onda capturada:

Resolução: o ADC opera com uma resolução de 12 bits. Isso significa que a tensão de referência (tipicamente de 0V a 3.3V) é quantizada em 4096 níveis distintos. Esta granularidade (aproximadamente 0,8 mV por incremento) garante uma excelente fidelidade vertical para a renderização do sinal na tela do osciloscópio, mitigando ruídos de quantização visíveis.

Taxa de amostragem: o hardware suporta taxas de conversão de até 1 MSPS (milhão de amostras por aegundo). Como o requisito do projeto é medir sinais de até 10 kHz (e até sua 5ª harmônica), pelo Teorema de Nyquist, seria necessária uma taxa de pelo menos 20 kS/s. A capacidade de 1 MSPS permite aplicar um fator de oversampling muito superior (entre 100 kS/s e 200 kS/s), garantindo pontos suficientes para reconstruir a onda de forma suave e contínua no display.

Sequenciadores e gatilhos de hardware: em vez de a CPU interrogar o ADC continuamente (polling), o módulo possui Sequenciadores de Amostra (Sample Sequencers). O projeto o configura para ser engatilhado diretamente pelo Timer. Quando a conversão de uma amostra termina, o próprio hardware do ADC gera a interrupção de fim de conversão, acionando a ISR que alimenta o RTOS.


### Temporizadores de propósito geral (timers / GPTM):

A base de tempo (eixo horizontal) do osciloscópio depende da precisão com que as amostras são espaçadas. Para isso, utiliza-se um módulo de temporizador de 32 bits em modo periódico.

Determinismo de aquisição: O Timer atua como o metrônomo do sistema. Ao configurar seu registrador de reload, define-se a frequência exata de amostragem. O recurso mais crítico utilizado aqui é a capacidade de Gatilho de Hardware (Hardware Trigger) para o ADC. Quando o Timer zera, um pulso elétrico interno no barramento do microcontrolador manda o ADC iniciar a conversão imediatamente. Isso elimina completamente o jitter de software (pequenos atrasos que ocorreriam se uma thread do RTOS fosse responsável por mandar o ADC ler o sinal), garantindo que o intervalo $\Delta t$ entre cada amostra seja matematicamente constante.

Malha de Controle da IHM: Quando o usuário altera a escala de tempo (Timebase) do osciloscópio no menu, a arquitetura recalcula o período e atualiza dinamicamente o registrador deste Timer, alterando fisicamente o ritmo do hardware para adaptar o enquadramento do sinal.	

### Portas de Entrada e Saída (GPIO - General-Purpose Input/Output)

As portas GPIO são os canais de roteamento para a interface do módulo de expansão (BoosterPack). Elas desempenham dois papéis fundamentais com configurações distintas:


Detecção de Eventos (Entradas): Os pinos conectados aos botões e ao joystick digital são configurados como entradas com resistores de pull-up internos. Mais importante, o controlador de GPIO é configurado para detectar sensibilidade de borda (borda de descida para quando o botão é pressionado). Essa detecção em hardware gera a requisição de interrupção que acorda a ISR de IHM, dispensando a necessidade de laços de varredura (polling) e economizando ciclos preciosos do núcleo ARM.






Funções Alternativas (Saídas e Barramentos): O Tiva possui um sistema de multiplexação de pinos. Para a comunicação com o display LCD, pinos de GPIO específicos são remapeados internamente para atuar como as linhas de dados, clock e controle do módulo SSI (Synchronous Serial Interface - a implementação da arquitetura SPI pela Texas Instruments), permitindo transmissões de blocos de pixels em alta velocidade.


### Seção 3: Módulo de expansão: BoosterPack


O Módulo de Expansão (BoosterPack), especificamente o modelo Educacional MKII, atua como a interface física central entre o usuário e o núcleo computacional do osciloscópio. Ele é projetado para ser acoplado diretamente sobre a placa base do microcontrolador Tiva C (EK-TM4C1294XL) através de conectores e barramentos de pinos padronizados.  

Essa arquitetura de hardware sobreposto (stack) elimina completamente a necessidade de roteamento de cabos externos ou o uso de matrizes de contatos (protoboards), garantindo alta confiabilidade elétrica e mitigando a introdução de ruídos mecânicos nos sinais de controle. Além de estabelecer as vias de comunicação de dados (como os barramentos SPI e os pinos de GPIO), essa conexão direta provê toda a alimentação elétrica necessária para o funcionamento do display e dos atuadores , utilizando a energia regulada de 3.3V proveniente nativamente da própria placa base.  

A interface com o usuário centralizada neste módulo é composta por duas frentes de hardware distintas: os periféricos de entrada (interação física) e o periférico de saída (visualização gráfica).

3.1 Periféricos de Entrada (Interação e Controle)

A navegação pelos menus e o controle dos estados operacionais do osciloscópio dependem da leitura determinística de componentes eletromecânicos, que geram interrupções no microcontrolador via pinos de Entrada/Saída de Propósito Geral (GPIO).  

Botões Táteis (Push Buttons): O BoosterPack dispõe de dois botões de ação momentânea. Eletricamente, eles operam interrompendo ou fechando o contato com o referencial de terra (GND). Para garantir a estabilidade lógica (evitando flutuações e leituras falsas quando o botão não está pressionado), a configuração de hardware exige a habilitação de resistores de pull-up internos nos pinos correspondentes do microcontrolador. O acionamento de um botão transita o sinal lógico de '1' (ALTO) para '0' (BAIXO), gerando uma interrupção de borda de descida que é tratada pela respectiva ISR.

Joystick Analógico/Digital: Utilizado primariamente para navegação na interface (Eixo Y para rolagem de menu e Eixo X para edição de valores). O componente possui duas funcionalidades integradas. A primeira é um contato metálico vertical (Select), que atua como um terceiro botão, mapeado também como GPIO com interrupção de borda. A segunda funcionalidade reside nos dois potenciômetros acoplados aos eixos X e Y. Para a interface proposta (navegação por itens), o deslocamento dos eixos não exige resolução metrológica, permitindo que a leitura seja tratada por comparadores lógicos simples de limites de tensão ou mapeamento direto para pinos digitais secundários, dispensando o consumo de recursos computacionais pesados associados a uma leitura contínua via ADC do joystick.  

3.2 Periférico de Saída (Display Gráfico)

A visualização contínua do sinal elétrico amostrado e a navegação pelo menu de parâmetros (Timebase, Volts/div, Trigger) ocorrem no display TFT LCD colorido do BoosterPack.  

Matriz Ativa e Resolução: O display possui uma resolução física de 128×128 pixels , compondo uma grade endereçável que a Thread_IHM utiliza para posicionar tanto os caracteres de texto do menu quanto o traçado numérico da onda digitalizada.  

Controlador Gráfico Interno: A tela é gerenciada por um controlador IC embutido (tipicamente da família HX8353E ou ST7735, comuns no MKII). Este controlador possui memória RAM própria de vídeo (VRAM). O microcontrolador não precisa refrescar ativamente os pixels na tela; ele apenas envia as atualizações (novos pixels da onda ou comandos de limpeza de tela), economizando tempo de CPU.

Interface de Comunicação (SPI): Para garantir que a renderização dos 16.384 pixels ocorra dentro da janela temporal de atualização requerida (a cada 300 ms), a comunicação entre a placa base e o controlador do LCD não ocorre de pino a pino de forma isolada, mas através de um barramento Serial Peripheral Interface (SPI). O Tiva C utiliza seu módulo de Interface Serial Síncrona (SSI) configurado em alta velocidade para atuar como Mestre (Master), empurrando os dados estruturados no formato RGB (ou índice de cores suportado pela biblioteca Graphics Library) para o display escravo em um fluxo contínuo de bits.


### Seção 4: Camada de abstração de hardware: TivaWare

O desenvolvimento de software embarcado para microcontroladores complexos como o ARM Cortex-M4 exige o gerenciamento de centenas de registradores mapeados em memória para configurar periféricos, clocks e interrupções. Para abstrair essa complexidade e garantir a robustez do código do osciloscópio, o projeto utiliza a TivaWare Peripheral Driver Library, a camada de abstração de hardware (HAL) oficial fornecida pela Texas Instruments.

### Abstração de registradores e manutenibilidade:


Em vez de utilizar a manipulação direta de bits (bit-banging e máscaras lógicas em endereços hexadecimais), o código-fonte emprega chamadas de funções em linguagem C com nomenclaturas padronizadas e semânticas claras. Por exemplo, a ativação de um periférico é realizada por meio da função SysCtlPeripheralEnable() em vez de escrever diretamente no registrador RCGC. Isso elimina erros crônicos de deslocamento de bits (bit-shifting) e torna o código autodocumentado, facilitando revisões e a manutenção da base de código do osciloscópio.

### Configuração do front end analógico (ADC e yimer)

As APIs do TivaWare são cruciais para a amarração do hardware responsável pela aquisição dos sinais. A biblioteca provê funções modulares para:

Configurar os sequenciadores do ADC e definir quais pinos lerão o sinal analógico (ex: ADCSequenceConfigure()).

Configurar o timer de 32 bits no modo periódico para ditar a base de tempo matemática do instrumento.

Estabelecer a conexão física interna de gatilho (Hardware Trigger), vinculando o esgotamento do Timer ao início da conversão do ADC, garantindo o determinismo temporal exigido pelo sistema sem a necessidade de intervenção do software.

###Gerenciamento do NVIC e Interrupções

A configuração do Controlador de Interrupções Vetorizadas Aninhadas (NVIC), fundamental para o planejamento de escalonamento do projeto, é integralmente tratada por esta camada. O TivaWare oferece as funções para habilitar as interrupções específicas de cada periférico (como o fim de conversão do ADC e as bordas de descida dos botões GPIO) e, criticamente, para definir as prioridades numéricas de interrupção (via funções como IntPrioritySet()). Isso assegura que o vetor de interrupção do ADC não sofra atrasos em favor de periféricos menos críticos.

### Interface de comunicação e GPIO:

Para a integração com o módulo de expansão (BoosterPack), a biblioteca simplifica a configuração das matrizes de pinos (Pin Muxing). As funções do TivaWare permitem definir resistores de pull-up internos para os botões físicos e parametrizar o periférico SSI (Synchronous Serial Interface) para operar sob o protocolo SPI. Isso agiliza o empacotamento e a transmissão em alta velocidade do Buffer_Plotagem para o controlador gráfico da tela LCD TFT.


###Integração com o ambiente de desenvolvimento:

A biblioteca é desenhada para se integrar nativamente às toolchains e ambientes de desenvolvimento unificados padrão da indústria, como o compilador do Keil µVision 5. A vinculação (linking) direta das bibliotecas pré-compiladas do TivaWare na configuração do projeto garante estabilidade na geração do binário, otimização do tamanho da memória Flash consumida e compatibilidade irrestrita com as diretivas de interrupção e stack demandadas pelo núcleo Cortex-M4.


### Seção 4: ThreadX:

Para orquestrar a execução das rotinas de cálculo, atualização gráfica e o tratamento de interrupções de hardware com determinismo, a plataforma de software adota o Eclipse ThreadX (anteriormente Azure RTOS ThreadX). Trata-se de um Sistema Operacional de Tempo Real (RTOS) altamente otimizado para microcontroladores ARM Cortex-M, caracterizado por sua pequena pegada de memória (footprint) e trocas de contexto (context switching) ultrarrápidas em nível de ciclo de instrução.


O ThreadX fornece os serviços de infraestrutura fundamentais sobre os quais a arquitetura do osciloscópio é construída. O uso desta plataforma dispensa o desenvolvimento de laços infinitos complexos (super-loops) e garante o cumprimento rigoroso dos prazos do sistema através dos seguintes mecanismos:

###Gerenciamento de Threads e Escalonamento: 
A plataforma substitui o fluxo de execução linear por um modelo multitarefa. O escalonador do ThreadX utiliza um sistema preemptivo baseado em prioridades (variando tipicamente de 0 a 31, onde prioridades numericamente menores indicam maior urgência).

O sistema permite instanciar entidades independentes (tx_thread_create), como a Thread_Processing e a Thread_IHM, cada uma com seu próprio contexto de CPU e fluxo lógico.

O escalonador garante que a tarefa pronta para execução de maior prioridade possua o controle irrestrito da CPU Cortex-M4, preempcionando imediatamente tarefas de prioridade inferior assim que um evento crítico (como a disponibilidade de amostras analógicas) ocorrer.

### Gerenciamento Dinâmico de Memória e Pilhas:

O provisionamento de recursos na memória SRAM é gerenciado de forma segura e encapsulada pelo RTOS. Durante a inicialização do sistema, o ThreadX utiliza Byte Pools (TX_BYTE_POOL) para particionar um bloco de memória principal. A partir deste agrupamento, a plataforma aloca dinamicamente, de forma segura, os blocos de memória contíguos necessários para as pilhas (stacks) individuais de cada thread. Essa abordagem modular previne o transbordamento de memória (stack overflow) entre tarefas críticas e garante isolamento estrutural durante a execução concorrente.

### Sincronização e Comunicação Interprocessos (IPC):

A plataforma ThreadX disponibiliza as primitivas de comunicação vitais para que a arquitetura funcional troque dados de maneira segura e livre de condições de corrida:

Semáforos Contadores (tx_semaphore_): Utilizados para o padrão produtor-consumidor. Permitem que a ISR do ADC sinalize a conclusão de uma conversão de forma atômica e não bloqueante, acumulando contagens para que a Thread_Processing as consuma sequencialmente.

Mutexes com Herança de Prioridade (tx_mutex_): O RTOS fornece mecanismos de exclusão mútua para proteger a Struct_Config e o Buffer_Plotagem. O diferencial da plataforma ThreadX é o suporte nativo à herança de prioridade (Priority Inheritance), funcionalidade crítica ativada na arquitetura para impedir que a Thread_Processing (alta prioridade) fique eternamente bloqueada caso a Thread_IHM (baixa prioridade) sofra preempção enquanto detém o acesso às variáveis globais.

Flags de Eventos (tx_event_flags_): O sistema suporta grupos de flags de 32 bits que operam de forma independente. O acionamento assíncrono de botões via ISR utiliza este serviço para "setar" bits individuais, permitindo que a thread de interface aguarde múltiplos eventos lógicos consolidados em uma única estrutura otimizada.

### Serviços de Temporização e Timeouts

O RTOS mantém sua própria contagem de tempo (o Tick do sistema) orientada pelo temporizador do sistema (SysTick) do núcleo ARM. A arquitetura do osciloscópio explora esse serviço nativo principalmente na função de espera da IHM. Utilizando o recurso de Timeout nas chamadas de bloqueio (como na espera pelas flags de evento), o ThreadX garante o despertar pontual da rotina gráfica a cada 300 ms, eliminando a necessidade de programar temporizadores de hardware adicionais apenas para cadenciar a taxa de atualização do display LCD.
