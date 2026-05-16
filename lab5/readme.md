### Relatório dos laboratórios 5a e 5b


## Tabela 1:

| Thread Name | Entry Function | Stack Size | Priority | Auto Start | Time Slicing |
|-------------|----------------|------------|----------|------------|--------------|
| thread 0 | thread_0_entry | 1024 | 1 | yes | no |
| thread 1 | thread_1_entry | 1024 | 16 | yes | 4 |
| thread 2 | thread_2_entry | 1024 | 16 | yes | 4 |
| thread 3 | thread_3_and_4_entry | 1024 | 8 | yes | no |
| thread 4 | thread_3_and_4_entry | 1024 | 8 | yes | no |
| thread 5 | thread_5_entry | 1024 | 4 | yes | no |
| thread 6 | thread_6_and_7_entry | 1024 | 8 | yes | no |
| thread 7 | thread_6_and_7_entry | 1024 | 8 | yes | no |
-------------------------------------------------------------------
-------------------------------------------------------------------


## Tabela 2:


| Name | Control Structure | Size | Location |
|------|------------------|------|----------|
| byte pool 0 | byte_pool_0 | 9120 (DEMO_BYTE_POOL_SIZE) | byte_pool_memory |
| block pool 0 | block_pool_0 | 100 (DEMO_BLOCK_POOL_SIZE) | pointer |
| event flag 0 | event_flags_0 | 0 | - |
| mutex 0 | mutex_0 | 0 | - |
| semaphore 0 | semaphore_0 | 0 | - |
| queue 0 | queue_0 | 800 (100 * sizeof(ULONG)) | pointer |
| thread 0 | thread_0 | 1024 (DEMO_STACK_SIZE_) | pointer |
| thread 1 | thread_1 | 1024 (DEMO_STACK_SIZE_) | pointer |
| thread 2 | thread_2 | 1024 (DEMO_STACK_SIZE_) | pointer |
| thread 3 | thread_3 | 1024 (DEMO_STACK_SIZE_) | pointer |
| thread 4 | thread_4 | 1024 (DEMO_STACK_SIZE_) | pointer |
| thread 5 | thread_5 | 1024 (DEMO_STACK_SIZE_) | pointer |
| thread 6 | thread_6 | 1024 (DEMO_STACK_SIZE_) | pointer |
| thread 7 | thread_7 | 1024 (DEMO_STACK_SIZE_) | pointer |
-----------------------------------------------------------
-----------------------------------------------------------

### Diagrama de Objetos UML
![Diagrama de Objetos UML](uml.png)

### Explicação do passo a passo do laboratório 5b

Para este laboratório, desenvolvemos um código no qual utilizamos uma thread para fazer um LED piscar, permanecendo aceso por um segundo e, em seguida, apagado por mais um segundo.

Quando o microcontrolador é energizado ou reiniciado, ele entra no estado de reset e acessa o vetor de exceções. Esta é uma tabela, localizada no início da memória Flash (endereço 0x00000000), que a CPU utiliza para mapear e buscar os endereços das rotinas de tratamento de interrupções, falhas de hardware (como HardFault) e exceções do sistema (como SysTick e PendSV). O processador entra nesse vetor logo no reset devido a uma característica arquitetural fixa do ARM Cortex-M, que sempre busca suas primeiras instruções nesses endereços iniciais. O primeiro valor lido nessa tabela é carregado no registrador MSP (Main Stack Pointer), definindo o topo da pilha na memória RAM. O segundo valor (no endereço 0x00000004) contém o endereço do Reset Handler, que é o ponto de entrada principal do programa e faz parte do código de inicialização do sistema, responsável por preparar o ambiente de execução de forma segura


Como após um reset os registradores, a RAM e os periféricos encontram-se em um estado desconhecido, o Reset Handler (localizado no arquivo em linguagem assembly startup_TM4C129.s) assume a tarefa de organizá-los. Ele assegura que o Stack Pointer está correto e copia os valores iniciais das variáveis globais e estáticas (a seção .data do programa compilado) da memória Flash para a memória RAM, além de preencher com zeros as variáveis não inicializadas (seção .bss). Após essa preparação da memória, o código de inicialização finaliza as configurações mais primitivas do processador e, por fim, realiza a chamada para a nossa função main().


Na função main(), configuramos os periféricos iniciais do sistema através do TivaWare: ajustamos o clock principal para 120 MHz e habilitamos o GPIO para a escrita no LED do usuário, localizado na Porta N, Pino 1. Em seguida, chamamos a função tx_kernel_enter(), que é nativa do ThreadX. Ela nunca retorna à main(); em vez disso, inicializa as estruturas internas do sistema operacional e invoca a função tx_application_define, onde declaramos nossos objetos do RTOS. Quando a execução do tx_application_define é concluída, o controle é transferido para o escalonador de tarefas (scheduler). O escalonador é o núcleo do RTOS, consistindo em um loop contínuo (o thread scheduling loop) que avalia a lista de threads prontas para execução e entrega o uso do processador para aquela que possui a maior prioridade no momento.


Na API do ThreadX, antes de criarmos uma thread, precisamos preparar a memória RAM que abrigará sua pilha (stack). Para isso, aproveitamos o ponteiro first_unused_memory que nos é fornecido como parâmetro pela própria função tx_application_define. Esse ponteiro indica o início da área livre de memória RAM após a alocação de variáveis globais do sistema. Utilizamos então a função tx_byte_pool_create para 'formatar' essa área livre (definindo um tamanho de 2048 bytes), inserindo cabeçalhos de controle e transformando-a em um Byte Pool", que age como um gerenciador dinâmico de memória. Com o pool criado, o ThreadX consegue fatiar esse bloco com segurança, alocando e liberando espaços sob demanda para as threads, atuando de forma semelhante a um malloc(), porém otimizado e seguro para tempo real.

Tendo o Byte Pool configurado, procedemos com a criação dinâmica da nossa thread. Primeiro, utilizamos a função tx_byte_allocate para solicitar ao Byte Pool recém-criado um bloco de memória específico (por exemplo, 1024 bytes). O gerenciador encontra um espaço livre e nos devolve um ponteiro com o endereço inicial dessa fatia, que servirá exclusivamente como a pilha desta nova thread. De posse desse ponteiro, chamamos a função tx_thread_create para instanciar a tarefa no sistema. Nela, definimos a função de entrada (o código que a thread executará), passamos o ponteiro da memória alocada, o tamanho dessa stack, a prioridade de execução da thread, e parâmetros de fatiamento de tempo (time-slice) e autoinicialização. Uma vez criadas com a opção de autostart, essas threads entram no estado Ready (Pronta). Vale ressaltar que os estados possíveis de uma tarefa no ThreadX são Ready, Suspended, Executing, Terminated e Completed. Conforme o escalonador do RTOS roda, ele seleciona as tarefas no estado Ready e as leva ao estado Executing.

Por fim, na implementação da função de entrada da nossa thread, criamos um loop infinito que acende o LED e invoca a função tx_thread_sleep(100). Utilizamos o valor de 100 ticks porque a frequência do temporizador do sistema operacional, baseada na configuração do arquivo assembly e do tx_user.h, é de exatos 100 ticks por segundo; assim, garantimos um atraso preciso de 1 segundo. Quando a thread solicita esse sleep, a CPU não fica travada contando o tempo. O ThreadX altera o estado desta tarefa de Executing para Suspended e invoca o escalonador para repassar o uso do processador para outra thread pronta. Como nosso código possui apenas uma única tarefa principal, o processador passa a executar uma thread ociosa interna do sistema durante esse período de espera, apenas contabilizando as interrupções do SysTick. Isso garante o funcionamento do timer e evita o gasto inútil de processamento que ocorreria em uma lógica de espera ativa (polling), até que nossa thread seja acordada novamente para apagar o LED.
