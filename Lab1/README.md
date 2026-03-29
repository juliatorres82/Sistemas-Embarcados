# Relatório do laboratório 1

**Disciplina:** Sistemas Embarcados - ELEW32 - S71  
**Alunos:**
* André Astrigi Augustin ([andreaugustin](https://github.com/andreaugustin))
* Julia Mariano ([juliatorres82](https://github.com/juliatorres82))

---

### Após atribuir os símbolos pré definidos do compilador à variáveis globais: quais são os cuidados que devemos ter para que o compilador não os descarte?

O compilador faz automaticamente uma otimização do código antes de compilá-lo. Dessa forma, se – assim como estávamos fazendo no início – uma variável é apenas declarada mas nunca utilizada, elas são excluídas pelo otimizador, sem nunca serem realmente armazenadas na memória.

Para contornarmos isso, utilizamos:
* **Tipo “volatile” nas variáveis:** confere mais rigidez a elas, “avisando” ao compilador que seus valores podem ser mudados a qualquer momento, então, devem ser armazenados na memória sem sofrer otimização indevida. No entanto, somente com isso, não conseguimos contornar o problema de elas terem sido descartadas.

Depois, diminuímos o grau de otimização do compilador dentro das configurações do projeto (em **Options for Target -> C/C++ -> Optimizer**), tirando o valor default (-O1) e o setando para -O0. Porém, ainda assim nossas variáveis continuaram sendo excluídas antes da compilação.

![Config](imagem/img01.png)  
*Figura 1: Watch Window inicial.*

> Verificamos o arquivo **blinky.map**, onde conseguimos rastrear as variáveis:

![Arquivo blinky.map](imagem/img02.png)  
*Figura 2: Rastreamento de variáveis no arquivo .map.*

Por fim, resolvemos o problema criando uma função, **“Caller”**, que apenas reatribui os próprios valores das variáveis globais a elas mesmas. Essa função foi chamada na main para que ela própria não fosse removida por não ter sido utilizada. Assim, conseguimos rastrear as variáveis globais do sistema através da janela **Watch**, que mostra os valores atuais daquelas variáveis.

![Janela Watch](imagem/img03.png)  
*Figura 3: Visualização das variáveis na Watch Window.*

---

### Ao executar o programa, como visualizar o valor dos símbolos pré-definidos?
No modo debug, em **“Watch windows”**.

![Mapeamento de variáveis](imagem/img04.png)  
*Legenda: Todas as variáveis, com exceção dos ponteiros, conseguiram ser devidamente mapeadas. Na imagem, podemos ver o valor atribuído a cada uma delas.*

---

### Quais os valores dos símbolos pré-definidos que você apresentou?
* **Line:** recebe o valor da linha em que ocorre a declaração do símbolo (no nosso caso, linha 53).
* **Date, time, file:** são ponteiros (porque são strings, um vetor de tipo char).
* **stdc:** flag que indica se o compilador está (1) ou não (0) usando padrão C. No nosso caso, está.
* **arquitetura_arm:** indica a família do microcontrolador que estamos utilizando. No nosso caso, ARMv7 (indicado pelo número 7).
* **arm_arch_profile:** 0x004D, em ASCII, corresponde à letra M. Isso indica que o perfil do processador é do tipo Cortex-M.
* **stdc_version:** versão do do padrão da linguagem C que o compilador está usando.
* **gnu e gnuc_minor:** (4 e 2, respectivamente) mostram que estamos utilizando um compilador com a base GCC 4.2.
* **arm_ver:** indica a versão do compilador ARM.

---

### Qual a utilidade destes símbolos no desenvolvimento de SW embarcado?
Por meio deles, conseguimos ter acesso a informações das configurações exatas de compilação de um projeto. Isso é muito útil para manutenções, verificações e ajustes de compilação.

---

### Quais os comandos referentes a controle da execução (passo-a-passo, step-over, step-out, breakpoints,...)?
Quando entramos no modo debug, os comandos de controle principais são: 
* **step:** entra dentro de uma função para simular sua execução (por exemplo, entra na função Delay).
* **step over:** executa um comando inteiro e depois pula para o próximo (por exemplo, executa toda a função Delay).
* **step out:** termina a função atual e volta para a linha em que ela foi chamada.
* **breakpoints:** lugares onde podemos “congelar” o código e visualizar as informações de memória naquele exato ponto.

---

### Como visualizar os registradores da CPU?
Os registradores da CPU (r0, r1, sp, pc) podem ser visualizados, no modo debug, na janela **“Register Window”**.

![Register Window](imagem/img05.png)  
*Figura 4: Janela de Registradores da CPU.*

---

### Como visualizar os registradores periféricos integrados?
No modo debug, no menu superior, em **Peripherals -> System Viewer**.

![Menu Peripherals](imagem/img06.png)  
![System Viewer](imagem/img07.png)  
*Figuras 5 e 6: Acessando os registradores periféricos.*

---

### Como visualizar/modificar endereços específicos da memória?
No modo debug, na aba **“Watch memory”**.

![Watch Memory](imagem/img08.png)  
*Figura 7: Visualização da memória.*

---

### Como visualizar o valor de variáveis e expressões?
No modo debug, abrindo a janela **“Watch Windows”**.

---

### Por que nem todas as variáveis podem ter seus valores visualizados?
Algumas porque são ponteiros, outras porque sofreram otimização, isto é, o compilador as exclui do código antes mesmo de ele ser compilado, caso julgue tais variáveis desnecessárias (quando não são utilizadas, ou não precisavam ser utilizadas).

---

### Qual o papel do comando “Options for target”?
É onde definimos o compilador, o grau de otimização do otimizador, o linker, qual dispositivo estamos utilizando, a frequência do clock (na aba “target”), definir se queremos utilizar o modo debug real (com a placa física conectada) ou fazer uma simulação.

![Options for Target](imagem/img09.png)  
*Figura 8: Menu Options for Target.*

---

### Qual o papel do comando “Manage Run Time Environment”?
É uma aba de gerenciamento de componentes de software. Ele lista os componentes disponíveis para o microcontrolador selecionado no projeto, lida com as diferentes versões de um mesmo componente dentro de um projeto, identifica conflitos entre componentes de software (por exemplo, não é possível selecionar múltiplas interfaces LCD).

![Doc ARM](imagem/img10.png)  
*Figura 9: Imagem extraída da documentação ARM.*

![Projeto Atual](imagem/img11.png)  
*Figura 10: Manage Run-Time Environment do nosso projeto.*

---

### Qual o papel do comando “PackInstaller”?
É onde conseguimos instalar pacotes direcionados ao microcontrolador que estamos utilizando.

![Pack Installer](imagem/img12.png)  
*Figura 11: Interface do Pack Installer.*

---

### O que acontece se retirarmos o item CMSIS (verde) dos itens do projeto?
O código não compila. O CMSIS é um “arquivo” que funciona como uma camada de software padronizada para todos os dispositivos ARM, traduzindo o código em C ou C++ para o hardware do microcontrolador.
