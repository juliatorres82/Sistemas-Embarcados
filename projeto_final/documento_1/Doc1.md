# Documentação de Projeto – Parte 1
## CONOPS, Domínio do Problema, Especificação

---------------------------------
Projeto: Osciloscópio Digital 


Autores: André Astrigi Augustin 

Julia Mariano Torres da Silva

-------------------------------
## Parte 1a - CONOPS

### Introdução
O projeto consiste no desenvolvimento de um osciloscópio digital de pequeno porte, que será utilizado para visualização dos sinais que forem ligados a ele e suas características: o objetivo do sistema será capturar, processar e exibir estes sinais analógicos de tensão na faixa de 0V a 3V; poderão ser visualizados os sinais de entrada de até 2 kHz e ondas até o 5º harmônico.


Quanto à interação, o usuário poderá navegar entre duas telas: a de menu de configuração (em que será possível escolher dentre as opções de ajuste de parâmetros detalhados mais à frente neste documento) e a tela de visualização da onda, que poderá ser vista através do modo single-shot – de congelamento de um momento específico – ou contínuo, com atualizações periódicas a cada 300 ms.


### Descrição do sistema:
O Osciloscópio Digital foi concebido para operar como um instrumento de bancada em ambientes de laboratório, testes eletrônicos ou desenvolvimento de circuitos de baixa potência. O sistema atua como um elemento de diagnóstico conectado entre um circuito sob teste e o operador. A sua principal finalidade é capturar sinais físicos do mundo real e traduzi-los em uma representação gráfica compreensível, permitindo a análise visual de fenômenos elétricos de maneira rápida.


![imagem1](images/imagem1.png)
Conforme ilustrado no diagrama estrutural acima, o sistema interage com dois atores externos: o “Circuito” e o “Usuário”. Internamente, o sistema é composto por três blocos principais:


* Aquisição: responsável por ler o sinal elétrico contínuo, proveniente do circuito externo, e converter para digital

* Processamento e controle: processa os dados capturados e aplica as lógicas de trigger e formatação


*Visualização: gerencia a apresentação das informações geradas pelo processamento


O sistema possui duas fronteiras principais de comunicação com o meio externo:


*Interface de entrada analógica: conexão física que interliga o equipamento ao circuito sob teste, destinada exclusivamente à recepção unidirecional dos sinais elétricos.

*Interface Homem-Máquina: canal bidirecional de comunicação com o usuário. Atua como entrada para o recebimento de comandos de operação e como saída para exibição gráfica do comportamento do sinal capturado.


### Interface com o Usuário
A interface do sistema será feita visualmente através da tela do BoosterPack, enquanto os botões físicos da placa serão utilizados para navegação no menu e configurações. 

![](images/imagem2.png)

Quando no menu de configurações, o usuário poderá escolher dentre as opções de visualização: escalas vertical e horizontal, taxa de amostragem, nível e borda do trigger; as opções serão acessadas através do joystick (movimentação vertical e horizontal), e a seleção será feita através do seu pressionamento. Haverá um cursor para indicar a posição atual de seleção do usuário, para que a interface fique mais intuitiva

![imagem3](images/imagem3.png)


Quanto ao painel de visualização da onda, além da própria onda em si, teremos marcadores horizontais e verticais da escala, bem como as configurações escolhidas previamente pelo usuário. Também serão indicadas as teclas a se apertar para retornar ao menu ou para analisar via single-shot, ambos com os respectivos botões especificados para o usuário.


### Identificação dos StakeHolders
Os stakeholders deste projeto englobam todos os papéis e departamentos que possuem interesse direto ou indireto no ciclo de vida do osciloscópio digital, desde a sua concepção até o descarte final. No contexto corporativo da organização, os papéis e os seus respectivos representantes durante a elaboração deste CONOPS são definidos a seguir:

* Cliente/Mercado Consumidor: empresas eletroeletrônicas, laboratórios de calibração e profissionais autônomos que adquirirão o equipamento para suas bancadas de teste.
*Representante no CONOPS:* o departamento de Marketing de Produto / Comercial que traz as demandas consolidadas do mercado e viabilidade de vendas.


* Usuário Final: estudantes, técnicos e engenheiros que manusearão o instrumento diretamente para realizar o diagnóstico e análise de sinais elétricos. *Representante no CONOPS:* a equipe de Engenharia de Sistemas, encarregada de simular a experiência de uso para garantir a ergonomia e clareza da IHM.


* Engenharia de Desenvolvimento: os Engenheiros de Hardware e de Software responsáveis por projetar os circuitos, criar a arquitetura lógica e implementar o firmware do osciloscópio.
*Representante no CONOPS: líderes técnicos do projeto.*


* Manufatura e Produção: O setor fabril da empresa, responsável pela montagem das placas de circuito impresso, integração mecânica e testes de fim de linha de produção.*Representante no CONOPS:* Engenheiros de Processos e Manufatura, assegurando que o produto seja viável de ser fabricado em larga escala.


* Suporte Técnico e Assistência: Equipe pós-venda encarrega de prestar assistência aos clientes, realizar calibrações periódicas de metrologia e orientar o descarte adequado do equipamento. *• Representante no CONOPS:* o gestor de assistência Técnica / Manutenção, garantindo que o sistema seja fácil de diagnosticar e reparar caso apresente falhas. 


### Necessidades dos Stakeholders

Necessidades do cliente:
* Cumprimento dos requisitos de especificação técnica (leitura de 0V a 3V, suporte a sinais de até 2kHz e suas 5º harmônicas, modos de trigger, tela de menu, tela de visualização).


* Os resultados apresentados devem ser consistentes com os dados reais, isto é, espera-se um sistema confiável.


* Os sistemas embarcados utilizados devem estar de acordo com aqueles solicitados (placa Tiva e BoosterPack).


* As atualizações periódicas de 300ms devem ser consistentes, sem atrasos ou travamento.


Necessidades dos usuários finais:
* Apresentação de um cursor para indicar a posição de navegação no menu de configurações.


* Possibilidade de reajustar as configurações a qualquer momento (botão de redirecionamento para a tela de menu).


* Apresentação visual das opções escolhidas via menu na tela de visualização da onda – para facilitar reconfiguração caso necessário.


* Grid para representação dos intervalos de escala horizontal e vertical.


* O equipamento deve estar pronto para uso logo após ligado, sem necessidade de nenhum ajuste ou calibração inicial.


* O sistema deve possuir um comportamento previsível caso a entrada do usuário seja fora do padrão (por exemplo, de uma tensão acima de 3V), alertando o usuário.

Necessidades das equipes de suporte e manutenção técnica:

* O planejamento, a execução e o código do projeto devem estar bem documentados para facilitar a correção de bugs ou adição/retirada de estruturas posteriormente.


* O sistema deve possuir um comportamento previsível caso a entrada do usuário seja fora do padrão (por exemplo, de uma tensão acima de 3V), sem queimar a placa.


Necessidades das equipe de vendas e marketing:


* A interface gráfica precisa ser semelhante a de osciloscópios convencionais para que o público alvo das vendas já tenha familiaridade.


* O tamanho do hardware final deve ser pequeno em comparação aos osciloscópios tradicionais, para que o marketing foque na portabilidade.


* Baixo custo de produção em relação aos osciloscópios tradicionais para que o marketing foque no fato de ser uma alternativa economicamente viável.


### Cenários de Operação
- 6.1: Cenários de operação comum:


Cenário A: análise contínua de um sinal padrão.

* Situação: o usuário conecta um sinal senoidal (exemplo: de 1 kHz e amplitude de 2V na entrada da placa)


* Ação: o usuário liga o equipamento e, através do joystick, acessa o menu para configurar o modo "contínuo", nível de trigger em 1.0V (borda de subida), e ajusta as escalas vertical e horizontal para enquadrar a onda. Depois, retorna à tela principal.


* Resposta do sistema: o display do BoosterPack exibe a onda estabilizada, atualizando a imagem no grid a cada 300ms de forma fluida. O marcador de trigger fica visível no eixo Y, mostrando o ponto exato de sincronia. Todas as configurações escolhidas aparecem corretamente na tela.


Cenário B: captura de um evento específico via single-shot.


* Situação: O usuário está testando um circuito e precisa capturar um pico de tensão rápido e imprevisível que deve atingir 2.5V.


*Ação: O usuário navega até o menu, seleciona o modo "single-shot" e define o nível do trigger para 2.5V na borda de subida.

*Resposta do sistema: O osciloscópio entra em estado de espera e a tela congela. Assim que o circuito gera o pico e a tensão cruza os 2.5V, o sistema captura a janela de tempo correspondente, desenha a onda na tela e permanece congelado até que o usuário rearme o trigger ou mude de modo.

Cenário C: reconfiguração de escala.

* Situação: o sinal de entrada diminui de frequência. A onda na tela passa a mostrar apenas uma fração do ciclo, dificultando a análise.

* Ação: o usuário pressiona o botão de menu, o que sobrepõe a tela de configurações. Ele usa o joystick para aumentar a escala horizontal (tempo/divisão) e pressiona para confirmar.

* Resposta do sistema: ao sair do menu, a tela de visualização é retomada imediatamente. A onda agora aparece com a nova escala horizontal, sem que a captura tenha sido interrompida no background.

- 6.2) Cenários de operação anormal (casos de exceção):

Cenário D: trigger inalcançável.

* Situação: o sinal de entrada tem um pico máximo de 1.5V. No entanto, o usuário configurou o nível de trigger para 2.8V.

* Resposta do sistema: como a condição de disparo nunca é atingida, no modo single shot a tela ficará permanentemente congelada aguardando o evento. No modo contínuo, a tela continua atualizando a cada 300ms de forma dessincronizada, resultando em uma onda que parece "correr" horizontalmente pelo display, indicando ao usuário que o trigger não foi acionado.


Cenário E: sinal fora da faixa de tensão permitida (saturação):

* Situação: o usuário acidentalmente injeta um sinal que atinge picos de 3.5V (acima do limite do conversor ADC) ou apresenta componentes negativas discretas.

* Resposta do sistema: o hardware e/ou software de proteção atuam. Visualmente, a onda desenhada na tela do BoosterPack aparecerá "ceifada" (cortada) no topo (linha dos 3V) ou na base (linha do 0V). O sistema não deve travar, mas a representação gráfica indicará claramente a saturação da leitura e haverá um sinal ("!") de alerta mostrado na tela ao usuário.


Cenário F: sinal acima da frequência máxima suportada (> 2 kHz):

* Situação: o usuário conecta um sinal de 5 kHz na entrada.

* Resposta do sistema: como o limite de projeto para garantir a integridade das harmônicas é de 2 kHz, o ADC fará a amostragem de um sinal mais rápido do que sua capacidade nominal de processamento e exibição. O sistema exibirá aliasing, mostrando na tela uma onda de frequência muito mais baixa e com formato distorcido. O sistema continuará operando sem travamentos, mas o usuário observará um resultado visual incorreto, característico do limite físico do equipamento.


## Parte 1b - Domínio do Problema:

### Seção 1 - Metrologia e Osciloscopia

A metrologia é a ciência das medições e suas aplicações, fornecendo a base teórica para garantir a confiabilidade e precisão na quantificação de grandezas CAfísicas. No contexto deste projeto, a vertente aplicada é a osciloscopia, que consiste no estudo, visualização e medição de sinais elétricos que variam no domínio do tempo.  


Como instrumento metrológico, o osciloscópio permite a análise bidimensional do comportamento elétrico de um circuito. O eixo horizontal do gráfico, referenciado como escala H, é dedicado à representação do tempo, o que possibilita a extração de parâmetros como período e frequência. Já o eixo vertical, ou escala V, representa a amplitude da grandeza medida - neste caso, a tensão elétrica.  


Para a modelagem deste sistema específico, o domínio do problema está restrito à medição de sinais analógicos de tensão com níveis limitados entre 0 e 3V. Isso estabelece que o instrumento lidará unicamente com tensões positivas. Portanto, o escopo metrológico da solução determina que tanto as técnicas de medição quanto a representação gráfica devem ser adequadas para garantir a fidelidade, a resolução e a precisão do sinal estritamente dentro desta faixa dinâmica operacional.  


### Seção 2 - Teoria de Amostragem de Sinais e Teorema de Nyquis

A amostragem é o processo matemático e físico de conversão de um sinal analógico, contínuo no tempo e na amplitude, em um sinal discreto no tempo. No escopo do desenvolvimento de um osciloscópio digital, este é um dos pilares teóricos mais críticos, pois define a fidelidade com que a onda original poderá ser reconstruída e processada pelo sistema microcontrolado.O critério fundamental que rege a integridade desse processo é o Teorema de Amostragem de Nyquist-Shannon. A teoria estabelece que, para que um sinal contínuo de banda limitada seja perfeitamente representado pelas suas amostras discreta,  evitando a distorção conhecida como aliasing (sobreposição de frequências , a taxa de amostragem $f_{s}$ deve ser estritamente maior que o dobro da maior frequênciafmax presente no sinal. Matematicamente, a relação é definida por:


$f_{s}$ > 2 $\cdot$ $f_{max}$

Aplicando este domínio teórico aos requisitos operacionais do instrumento em desenvolvimento, o osciloscópio deve ser capaz de ler sinais de entrada com frequência fundamental de até 2 kHz, garantindo a captura de harmônicas até a 5ª ordem. A presença dessas harmônicas indica que a maior frequência de interesse $f_{max}$ que compõe o espectro do sinal é de 10 kHz (2 kHz $\times$ 5).  		Consequentemente, a especificação da plataforma de hardware e as rotinas de conversão devem garantir uma taxa de aquisição (amostragem) estritamente superior a 20 kHz. Apenas satisfazendo essa condição de Nyquist será possível mapear as variações rápidas do sinal de 10 kHz sem comprometer a forma de onda que será posteriormente desenhada na interface (display) do instrumento.



### Seção 3 -  Conversão Analógico-Digital (ADC)


A conversão analógico-digital (ADC) é o processo físico e matemático pelo qual um sinal elétrico contínuo em amplitude é quantizado e mapeado para um domínio discreto, gerando valores numéricos que podem ser manipulados por um sistema computacional. No escopo de um osciloscópio digital, o conceito de ADC representa a interface primária entre as grandezas metrológicas do mundo físico e o processamento lógico da interface.  


Um conceito central dentro deste domínio é a resolução da conversão, tipicamente expressa em bits. A resolução dita a quantidade de níveis discretos (ou "degraus") em que o fundo de escala do sinal pode ser fracionado. Sabendo que o instrumento projetado admite exclusivamente tensões positivas no intervalo fechado de 0 a 3V, a resolução determina a menor variação de tensão analógica, conhecida como quantum ou passo de quantização, que o sistema será capaz de detectar e representar. Uma quantização com resolução adequada é indispensável para minimizar o erro de quantização e garantir que o desenho da forma de onda no display apresente alta fidelidade em relação ao sinal original.  


Além da resolução em amplitude, a dinâmica do ADC engloba o conceito temporal de tempo de conversão, que é o atraso inerente à tradução da tensão lida para o dado digital correspondente. Para satisfazer o Teorema de Amostragem de Nyquist (discutido na seção anterior) e viabilizar a análise de sinais de entrada de até 2 kHz com harmônicas até a 5ª ordem, o processo de ADC deve ser suficientemente ágil. A latência de conversão não pode exceder o período estipulado pela taxa mínima de amostragem de 20 kHz, sob pena de perda de informações transitórias e descaracterização do sinal a ser visualizado. O entendimento do sincronismo do processo de conversão  é essencial para garantir a periodicidade estrita das amostras.


### Seção 4 - Sincronismo e Gatilho (Triggering)


A visualização de sinais dinâmicos e periódicos em um display exige que as amostras sejam atualizadas de forma cíclica na tela. Sem um mecanismo de referência referencial de tempo, a atualização contínua faria com que a forma de onda aparecesse instável ou "correndo" horizontalmente no visor, impossibilitando a análise metrológica. O conceito de sincronismo, comumente denominado trigger (gatilho), resolve esse problema ao definir uma condição lógica de disparo que alinha a captura temporal da onda a um ponto repetitivo e consistente do sinal.


O funcionamento fundamental do gatilho depende da configuração de parâmetros de osciloscópio específicos , sendo os principais: o nível de trigger e a borda de trigger.  


* O nível de trigger representa um limiar específico de tensão elétrica. Considerando o domínio de operação deste instrumento, esse nível deve ser configurável dentro da dinâmica de entrada do sistema analógico (entre 0 e 3V). 


* A borda de trigger define a transição direcional de interesse do sinal, podendo ser configurada para detectar uma inclinação positiva (borda de subida) ou uma inclinação negativa (borda de descida).  


Quando o sinal analógico em aquisição cruza o nível de tensão pré-estabelecido exatamente na direção da borda configurada, o evento de trigger é satisfeito. Esse evento demarca para o sistema de controle o instante de tempo zero ($t_0$), atuando como o marco inicial para o armazenamento e a plotagem subsequente das amostras no display. Ao fixar esse ponto de partida, o instrumento garante que ciclos sucessivos de um sinal periódico sejam desenhados exatamente na mesma posição da tela, resultando em uma imagem sobreposta, estável e adequada para a avaliação do usuário.


### Seção 5 - Modos de Operação e Atualização de Interface

A Interface Homem-Máquina (IHM) em um instrumento de medição é o domínio responsável por traduzir os dados numéricos brutos quantizados pelo sistema em representações visuais compreensíveis, além de permitir a entrada de parâmetros operacionais pelo usuário. No escopo de um osciloscópio digital, a estruturação da IHM gerencia a alternância entre o controle do instrumento e a observação dos fenômenos elétricos.  


O domínio do problema divide os modos do display em duas grandes categorias funcionais:

* Modo de Configuração: Camada da interface dedicada ao ajuste das variáveis lógicas e operacionais que governam a captura e exibição, englobando a alteração da taxa de amostragem, escalas verticais (escala V), escalas horizontais (escala H), além dos parâmetros de sincronismo, como nível e borda do gatilho (trigger).  

* Modo de Visualização do Sinal: Camada gráfica focada estritamente na plotagem e renderização temporal da forma de onda capturada. 


Dentro do modo de visualização, a dinâmica de atualização da tela obedece a duas filosofias distintas de aquisição de dados: 

* Modo Contínuo: O sistema realiza varreduras e atualizações cíclicas da tela. Para garantir que o usuário humano consiga perceber as mudanças do sinal sem sobrecarregar o processamento gráfico, introduz-se o conceito de taxa de atualização periódica, estipulada neste domínio com uma nova apresentação visual a cada 300ms. 

* Modo Single-shot (Disparo Único): Uma abordagem não periódica projetada para a captura de eventos transientes ou isolados. O sistema aguarda a ocorrência de uma única condição válida de trigger; assim que o sinal cruza o limiar, a janela temporal correspondente é congelada e retida indefinidamente no display para fins de análise estática, bloqueando novas atualizações até que o mecanismo seja explicitamente rearmado.

## Parte 1c – Especificação

### Introdução

O produto a ser desenvolvido é um instrumento de medição portátil executado sobre uma plataforma embarcada. Seu escopo restringe-se à leitura, processamento e exibição de sinais analógicos de tensão estritamente positiva (0 a 3V) com frequências de até 2 kHz, assegurando a representação íntegra de harmônicas até a 5ª ordem. A interface permitirá ao usuário navegar por menus de configuração para ajustar escalas (horizontal e vertical), taxa de amostragem e parâmetros de trigger (nível e borda), além de alternar entre os modos de exibição contínua ou de evento único. O equipamento não visa substituir instrumentos de bancada de alta frequência, nem possui suporte em hardware para leitura de tensões negativas.


## Estrutura do Sistema

![imagem4](images/imagem4.png)

O diagrama estrutural apresentado ilustra as fronteiras do sistema do Osciloscópio Digital e como suas partes lógicas e físicas interagem entre si e com o ambiente externo. O escopo do sistema engloba dois módulos principais — o módulo de hardware (Tiva) e o Boosterpack —, que intermediam a relação entre o circuito sob teste e o operador. A estrutura é composta pelos seguintes elementos e interações:

Entidades externas:

- Circuito elétrico: representa a fonte do fenômeno físico, gerando o sinal analógico contínuo que é injetado na entrada do sistema.
- Usuário: o operador do equipamento, responsável por inserir as configurações desejadas e consumir visualmente os resultados gerados.


Módulo de hardware (Tiva):

- Conversor ADC: unidade responsável por receber o sinal elétrico externo e convertê-lo. A pedido da interface de controle, ele ajusta a taxa de amostragem e envia as amostras digitais resultantes para a unidade de processamento.
- Processamento: núcleo lógico que recebe as amostras digitais do ADC, realiza o tratamento dos dados (como avaliação do trigger e escalonamento) e envia os dados consolidados para o display.


Boosterpack:


- Controles de navegação (joystick e botões): interface de entrada do sistema. Recebe a configuração física do usuário e atua em duas frentes: seleciona a taxa amostral diretamente no conversor ADC e seleciona os parâmetros e modos de exibição no display.
- Display gráfico (menu e oscilograma): interface de saída visual. Recebe os dados processados do módulo Tiva e os comandos de seleção dos controles de navegação para renderizar a interface final, fornecendo a visualização da onda e dos menus de volta para o usuário.

### Especificação Funcional

Aquisição e Processamento de SinaisRF-01

- RF-01 (Faixa Dinâmica de Entrada): O sistema deve receber e processar sinais analógicos de entrada cuja amplitude de tensão esteja estritamente no intervalo de 0 a 3V.

- RF-02 (Polaridade do Sinal): O sistema deve operar assumindo exclusivamente tensões de entrada positivas.  

- RF-03 (Banda de Frequência e Amostragem): O sistema deve ser capaz de amostrar sinais elétricos de até 2 kHz, processando matematicamente suas componentes harmônicas até a 5ª ordem.  

Sincronismo (Mecanismo de Trigger)

- RF-04 (Detecção de Gatilho): O sistema deve monitorar o sinal de entrada e identificar o evento de sincronismo (trigger) com base em parâmetros definidos pelo usuário.

- RF-05 (Ajuste do Nível de Trigger): O sistema deve permitir a configuração de um limiar de tensão (nível de trigger) contido dentro da faixa de 0 a 3V para o disparo da captura.  

- RF-06 (Seleção da Borda de Trigger): O sistema deve permitir que o usuário selecione a direção da transição do sinal para o disparo, alternando entre borda de subida (ascendente) ou borda de descida (descendente).  

Interface com o Usuário (IHM) e Modos de Exibição

- RF-07 (Alternância de Telas): O sistema deve permitir ao usuário alternar entre a tela de menu de configuração e a tela de visualização do sinal.  

- RF-08 (Configuração de Parâmetros): O sistema deve disponibilizar em sua interface o ajuste das seguintes variáveis operacionais: taxa de amostragem, escala vertical, escala horizontal, nível do trigger e borda do trigger.

- RF-09 (Modo de Visualização Contínuo): Quando configurado no modo contínuo, o sistema deve atualizar periodicamente a forma de onda renderizada no display a cada 300 ms.

- RF-10 (Modo de Visualização Single-shot): Quando configurado no modo single-shot, o sistema deve realizar uma única captura de um momento específico, congelando a imagem no display.

3.1.1) Especificação da Interface com o Usuário

A Interface Homem-Máquina (IHM) do osciloscópio é estruturada a partir dos elementos físicos do BoosterPack (display gráfico, joystick e botões de navegação). O comportamento funcional das interfaces e as regras de transição de dados são detalhados a seguir:


3.1.1 Especificação da Interface com o Usuário
- Alternância de Estados: O sistema deve alternar entre duas interfaces principais de operação: a Tela do Menu de Configurações e o Painel de Visualização da Onda.  

- Acesso ao Menu: A partir do painel de visualização, o pressionamento do [Botão 1] (Menu) deve interromper imediatamente a exibição gráfica atual e renderizar a tela de configurações em primeiro plano.  

- Retorno à Visualização: A partir da tela de configurações, o usuário deve navegar e selecionar o campo "voltar" para encerrar o menu e restabelecer o painel de visualização da onda.  


3.1.2 Tela do Menu de Configurações

Esta interface destina-se à parametrização e ajuste das variáveis lógicas que governam o instrumento.  

- Campos Exibidos: A tela deve listar textualmente os parâmetros de Escala Vertical, Escala Horizontal, Taxa de Amostragem, Nível do Trigger e Borda do Trigger.  

- Controle por Joystick: A movimentação vertical do joystick deve permitir a navegação entre as diferentes linhas de parâmetros, enquanto o movimento horizontal deve incrementar ou decrementar os valores numéricos ou opções disponíveis (sinalizados por ícones de "+" e "-").  

- Confirmação de Parâmetros: A seleção efetiva de uma variável ajustada deve ser realizada através do pressionamento mecânico (clique) do joystick.  

- Indicador de Foco: O menu deve apresentar um cursor visual claro para destacar em tempo real qual parâmetro está sob foco ou edição atual do operador. 


3.1.3 Painel de Visualização da Onda

Esta interface dedica-se à exibição metrológica do sinal elétrico capturado e à sinalização do status de controle. 

- Área do Oscilograma: O sistema deve desenhar a forma de onda do sinal analógico sobreposta a um grid geométrico de referência, composto por marcadores pontilhados que balizam as divisões de tempo e amplitude.  

- Cabeçalho de Escalas: A margem superior da tela deve indicar de maneira fixa os parâmetros de escala vertical ativa (ex: 1.0V/div), escala horizontal ativa (ex: 10ms/div) e o modo de captura selecionado (Ex: CONT ou Single-shot).  

- Sinalização Visual do Gatilho: O display deve projetar uma linha horizontal tracejada indicando o nível exato de tensão do trigger em relação ao eixo Y, permitindo ao usuário verificar o ponto de sincronismo sobre o sinal.  

- Painel de Controle de Gatilho: O rodapé da tela deve exibir um campo de status textual contendo o valor numérico do trigger (ex: Trig: 1.5V) acompanhado de uma seta indicativa da borda selecionada (borda de subida ou descida).  

- Rótulos dos Botões Físicos: O limite inferior da interface gráfica deve mapear as funções instantâneas dos botões de hardware, indicando explicitamente o [Botão 1] como atalho para o "Menu" e o [Botão 2] como controle para "Pause" ou rearmamento de captura.



### Especificação Não Funcional

Nesta seção, são estabelecidas as restrições e os critérios de qualidade do sistema, englobando atributos de desempenho, robustez, usabilidade e manutenibilidade.

- RNF-01 (Prontidão de Operação): O equipamento deve estar pronto para uso imediatamente após ser ligado, sem a necessidade de calibração inicial ou ajustes prévios.  

- RNF-02 (Desempenho de Renderização): As atualizações periódicas do display gráfico no modo contínuo devem ocorrer de forma consistente a cada 300 ms, sem atrasos ou travamentos perceptíveis ao usuário.  

- RNF-03 (Robustez contra Saturação): O sistema deve possuir um comportamento previsível perante a injeção de tensões fora da faixa nominal (acima de 3V), atuando para não queimar a placa. Nestas situações, o sistema não deve travar, devendo exibir uma representação gráfica ceifada acompanhada de um sinal ("!") de alerta para o operador.  

- RNF-04 (Robustez em Alta Frequência): O sistema continuará operando sem travamentos ao ser submetido a um sinal com frequência superior ao limite de projeto (acima de 2 kHz). A arquitetura de software deve suportar a sobrecarga, restringindo a falha apenas ao surgimento do efeito visual incorreto de aliasing.  

- RNF-05 (Usabilidade e Familiaridade): A interface gráfica de navegação e exibição precisa apresentar semelhança com a de osciloscópios convencionais, para que o público-alvo aproveite sua familiaridade prévia com o instrumento.  

- RNF-06 (Portabilidade): O tamanho físico do hardware final deve ser mantido reduzido em comparação aos osciloscópios de bancada tradicionais, garantindo a portabilidade do produto.  

- RNF-07 (Manutenibilidade de Software): O planejamento, a execução e o código do projeto devem possuir documentação detalhada, estruturada com o objetivo de facilitar a correção de bugs ou a futura adição e remoção de módulos funcionais. 


### Restrições

Esta seção define as restrições tecnológicas e metodológicas impostas ao projeto e ao seu processo de desenvolvimento, derivando principalmente do ambiente acadêmico e das exigências da disciplina. Estas restrições não descrevem o comportamento do sistema, mas sim os meios obrigatórios para a sua construção.


- RES-01 (Plataforma de Hardware): O projeto deve ser obrigatoriamente desenvolvido utilizando a placa microcontroladora Tiva em conjunto com a placa de expansão gráfica e de sensores BoosterPack.  

- RES-02 (Ambiente de Desenvolvimento): A codificação e compilação do firmware estão restritas ao uso do ambiente e compilador Keil. 

- RES-03 (Bibliotecas e Drivers): O desenvolvimento do software deve fazer uso das bibliotecas fornecidas no pacote Tiva Ware.  

- RES-04 (Sistema Operacional): A solução de software deve obrigatoriamente ser construída sobre o sistema operacional de tempo real ThreadX.  

- RES-05 (Arquitetura Obrigatória): A arquitetura do código da solução deve conter, no mínimo, a implementação de duas threads distintas e fazer uso de Rotinas de Serviço de Interrupção (ISRs) para o tratamento de eventos.  

- RES-06 (Método de Entrega): O controle de versão, a entrega final do código-fonte e a disponibilização dos artefatos do projeto devem ser realizados através da plataforma GitHub. 











