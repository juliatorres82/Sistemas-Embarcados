# LABORATÓRIO 6

**Alunos:** André Astrigi Augustin e Julia Mariano Torres da Silva

---

## Parte A:  TEMPORIZAÇÃO DE UMA ITERAÇÃO

Planejamos o desenvolvimento do código pautado nas seguintes regras, estabelecidas pelo fluxograma abaixo:

[fluxograma A](images/fluxo_parteA.jpg)

Para a parte A (temporização de uma iteração do loop de `ledblink`), utilizamos tanto a temporização via *disassembly* (**foto 1**), que é menos precisa (visto que não conseguimos estabelecer exatamente qual a quantidade de clocks por comando assembly), quanto a temporização via **SysTick** (**foto 2**).

Para o código em assembly, consideramos que:

- `STR` → 2 clocks  
- `LDR / LDRB` → 2 clocks  
- `SUBS` → 2 clocks  
- `MOV / MOVT / MOVW` → 1 clock  
- `CMP` → 1 clock  
- `BCS` → 3 clocks (considerando o salto)  
- `B` → 3 clocks (considerando o salto)  
- `BL.W` → 3 clocks  
- `PUSH` → 2 clocks  
- `BL` → 3 clocks  

[disassembly](images/img1.png)

Função `apaga_leds`: também contabilizada nos clocks.

No total, foram contabilizados **55 clocks**.

Quanto à temporização do **SysTick**, mais precisa, obtivemos como valor de uma iteração `0x2D` (**45 em decimal**) clocks. Como configuramos o clock do sistema para **100 MHz**, cada ciclo de clock equivale a **10 ns**. Portanto, cada iteração foi de **450 ns**.

[watch window](images/img2.png)

Com este valor em mãos, iniciamos a **Parte B**, de criação de diferentes tipos de escalonamento. Para o planejamento desta etapa, fizemos o seguinte fluxograma:

[fluxograma B](images/parteB.jpg)

Para cada uma das *threads*, fizemos a seguinte contabilização:

Como cada loop leva **450 ns** para ser executado, a contabilização de iterações (variável `repetition`) foi o inteiro mais próximo do tempo de execução previsto dividido por **450 ns**.

Para completar o período, utilizamos a função `tx_thread_sleep()`, que foi ativada durante o tempo calculado por:

```text
PERÍODO - TEMPO DE EXECUÇÃO / FREQUÊNCIA DOS TICKS DO THREADX
```
 (Para a contabilização dos ticks, escolhemos o valor default do sistema – de 100 Hz (vide documentação do ThreadX))

 ## RELATOS DOS EFEITOS NA TEMPORIZAÇÃO
 Visualmente, obtivemos resultados iniciais semelhantes em alguns cenários. Isso ocorreu porque, dentro da mesma thread, temos valores diferentes de sleep (que, como compreendemos, é contabilizado pelo hardware via SysTick independentemente de qual tarefa está ocupando a CPU). Por isso, em determinados momentos, TODOS os LEDs estavam desligados – mas apenas visualmente não tínhamos como saber se era porque todas as threads estavam em modo sleep ao mesmo tempo (com o sistema na Idle Thread) ou se uma delas estava executando (ou havia sido preemptada) exatamente durante a instrução da nossa função off_leds(), onde todos os pinos vão a zero. Por isso, quando retiramos o tempo de sleep dos nossos testes, conseguimos isolar as variáveis e observar muito mais claramente como as tarefas estavam de fato preemptando umas às outras.


Além dessa depuração visual, para fundamentar o comportamento do sistema, realizamos uma análise prévia de escalonabilidade. Para sabermos se o processador conseguiria atender a todas as tarefas sem estourar prazos, calculamos a taxa de utilização da CPU (U = tempo de execução / período) de cada uma delas. Obtivemos que a T1 consome 30% da CPU (300 ms / 1000 ms), a T2 consome 33,3% (500 ms / 1500 ms) e a T3 consome 20% (800 ms / 4000 ms).


Somando essas taxas, a utilização total do nosso sistema é de 83,3%. Essa matemática nos prova que a CPU não está sobrecarregada: o processador ficará ocupado executando nossas lógicas em 83,3% do tempo total, mas passará os outros 16,7% ocioso. Em suma, existe tempo de processamento suficiente para todo mundo. O fato de os prazos serem realmente cumpridos ou não na prática dependerá, portanto, exclusivamente das regras de preempção de cada algoritmo testado.


O que visualizamos e concluímos sobre a temporização, em geral, foi:


### A. Escalonamento por TIME SLICE de 50 ms, todas as tarefas com a mesma prioridade: 
Visualmente, conseguimos observar uma alternância rápida entre os 3 LEDs, variando entre períodos em que um deles acende e outros em que todos se apagam. Como a fatia de tempo (50 ms) é curta em relação ao tempo total de execução das tarefas, o sistema operacional realizou o escalonamento no formato Round-Robin.


Como as prioridades eram todas iguais, a preempção acontece exclusivamente pelo esgotamento da fatia de tempo. O ThreadX coloca as tarefas prontas em uma fila circular e concede a CPU por 50 ms a cada uma. O efeito prático na temporização é a total perda do determinismo de tempo real: os períodos e prazos não puderam ser obedecidos, pois uma tarefa longa (como a T1, que requer 300 ms) leva vários ciclos de revezamento aguardando as outras para conseguir concluir seu job, resultando em atrasos massivos na sua finalização.


## b. Escalonamento SEM time slice e SEM preempção. Prioridades: T1 > T2 > T3.
Neste caso, aplicamos as prioridades, mas utilizamos o recurso de preemption threshold do ThreadX para evitar que uma tarefa interrompa a outra em andamento. Visualmente, notamos que cada LED acendia sequencialmente e ficava contínuo pelo seu tempo exato de execução, sem piscar ou alternar. O escalonamento funcionou, portanto, de acordo com o modelo ‘run-to-completion’.


No entanto, no que diz respeito à temporização, concluímos que esse modelo causa violações ocultas de prazo: se a T3 (Baixa, com longos 800 ms de execução) estiver rodando, e chegar o momento do período da T1 (Alta, período curto de 1s) acordar, a T1 é forçada a aguardar a T3 liberar a CPU voluntariamente. Isso bloqueia a tarefa de alta prioridade de uma forma que pode não ser aceitável em em um sistema crítico.


## Escalonamento preemptivo por prioridade:
Visualmente, ficou claro que as tarefas de menor prioridade eram "cortadas" de imediato. Por exemplo, se o Led 3 estava aceso e a T1 acordava do seu sleep, o Led3 apagava instantaneamente e o Led1 assumia a execução.


 Como a CPU é sempre e imediatamente entregue à tarefa de maior prioridade pronta para executar, e a soma das taxas de utilização do processador permitia o atendimento de todas.


## D. Mutex (sem herança de priordadade) entre T1 e T3, solicitado no início e solto no meio da execução:
Neste teste, foi simulado o bug de INVERSÃO DE PRIORIDADE. Visualmente, o Led 1 (T1) sofreu alguns atrasos imprevisíveis para ligar. Analisando o fluxo de tempo, ocorreu o seguinte: a T1 preemptou a T3, mas foi bloqueada pelo sistema ao tentar adquirir o mutex que já estava retido pela T3. A T3 voltou a rodar para tentar soltar o mutex, mas acabou sendo preemptada pela T2 (média). Com isso, a tarefa de prioridade mais ALTA (T1) teve que esperar TODO o tempo de execução de T2 (de prioridade MÉDIA) MAIS o tempo de execução de T3 até que esta entregasse o mutex. 


## e. Mutex (com herança de prioridade) entre T1 e T3, solicitado no início e solto no meio da execução. 
 Visualmente, notamos o retorno da estabilidade do sistema, semelhante ao escalonamento da letra C, com pequenos atrasos controlados.


Neste modelo de escalonamento, quando a T1 bloqueou esperando o mutex da T3, o sistema elevou temporariamente a prioridade da T3 para o mesmo nível da T1 (Alta). Graças a isso, a T2 (média) não consegue mais preemptar a T3. A T3 executa sua zona crítica rapidamente, solta o mutex, tem sua prioridade rebaixada para o normal, e o ThreadX entregou a CPU e o mutex de volta para a T1. Os prazos voltaram a ser respeitados, minimizando o atraso da tarefa crítica de maior prioridade.

