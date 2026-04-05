 # Relatório do Lab 3: 
 ** Disciplina de Sistemas Embarcados – Prof. Douglas Renaux **

**Autores:** André Augustin e Julia Torres
**Versão:** 05/04/2026

---

## 1. Introdução
Este relatório refere-se ao laboratório 3, que previa o desenvolvimento de uma sub-rotina de processamento de imagens de baixo nível para o microcontrolador TM4C1294 
(Cortex-M4). As especificações da tarefa eram a implementação de uma função em Assembly ARM que calculasse o histograma de frequência de cores de uma imagem de 8 bits
(com o arquivo das imagens para análise disponibilizados previamente pelo professor). O objetivo principal deste laboratório foi o foco na aprendizagem de integração de 
linguagens (C++ e Assembly), medição de performance via ciclos de clock (dwt) e, principalmente, alinhamento de memória, o principal desafio para os autores durante o
desenvolvimento do projeto.

## 2. Planejamento das fases do processo de desenvolvimento

Para a resolução deste laboratório, seguiu-se a seguinte sequência de etapas:

Análise de requisitos: Criação de um histograma que representasse as frequências das colorações (de pixels) de uma imagem enviada por parâmetro;  função de análise]
da imagem e preenchimento do histograma deveria ser feita em Assembly.

Configuração do ambiente: Fizemos a preparação do projeto no Keil uVision com suporte a C++ e Assembly (ARM Compiler 6, Debugger Stellaris ICDI)

Desenvolvimento do protótipo em C++: Desenvolvemos, primeiramente, a função em C++, para depois passá-la para Assembly. Durante o desenvolvimento do protótipo, 
identificamos alguns pontos que necessitavam nossa atenção, especialmente em relação ao alinhamento de memória, que era diferente para os vetores com os quais estávamos 
trabalhando (8 bits para pixels, 16 bits para histograma), de modo que a iteração de um sobre o outro precisou ser adaptada.

Implementação em Assembly: Dividimos em duas etapas: primeiro a escrita da rotina de zeragem do histograma e depois o loop de contagem de pixels. Transpomos também 
para o assembly as modificações de acesso à memória dos vetores de acordo com o espaçamento de memória cada um (utilizamos algumas diretivas do assembly terminadas em H, 
half-word, outras em B, direcionadas a 1 byte; )

Depuração e Teste: Validação dos resultados na Watch Window – como os valores do tamanho da imagem e tempo de execução.

Medição de Performance: Implementação do contador DWT para análise de ciclos de clock.

## 3. Definição do problema a ser resolvido
O problema consiste em contabilizar a frequência de ocorrência de cada tom de cor (0 a 255) em uma imagem digital. A entrada é uma matriz de pixels de 8 bits e a 
saída deve ser um vetor onde cada posição armazena a contagem total de pixels daquela cor específica. 

## 4. Especificação da solução

A solução implementada foi uma subrotina em Assembly chamada EightBitHistogram. Ela recebe como parâmetros a largura da imagem, sua altura, seu ponteiro e o ponteiro 
do vetor de destino (o do histograma). Com os parâmetros altura e largura, é calculado o tamanho da imagem (que não pode ultrapassar um limite, 65536, e caso o faça, 
retorna 0). Caso o tamanho da imagem seja menor do que o limite, nossa função:

* 1. Cria um vetor de 256 posições, cada uma e 8 bits, que representa todas as possibilidades de valores de cor de um pixel da imagem [0, 255].
* 2. Zera todas as posições do vetor
* 3. Itera sobre cada pixel da imagem recebida (iterador “salta” de 16 em 16 bits, o tamanho de cada pixel da imagem) e armazena o valor do respectivo pixel (sua cor) 
em uma variável.
* 4. No vetor histograma, a posição correspondente ao valor da cor armazenada será incrementada em +1 (achamos mais um pixel daquela cor).
* 5. loop se repete até que tenhamos iterado sobre o tamanho total da imagem (altura x largura, ambos recebidos por parâmetro).
* 6. Retornamos o valor do tamanho da imagem (por R0, conforme o padrão da ARM Assembly).

## 5. Estudo da plataforma de HW
Neste laboratório, utilizamos como temporizador o contador interno da Tiva, assim como no laboratório 2. Também fizemos a mesma conexão UART para que as mensagens 
fossem mostradas na tela (como abaixo, na imagem 1 deste relatório).

## 6. Estudo da plataforma de SW
Para este Lab, o foco foi o uso direto de registradores do Cortex-M4 para a manipulação das variáveis. Para isso, tivemos que trabalhar constantemente com a janela 
de registradores do Keil (Register Window), bem como com a Watch Window (para validar o valor das nossas variáveis image_size e time).

## 7. Projeto (design) da solução
A solução utiliza uma arquitetura híbrida. O C++ gerencia a memória e os casos de teste, enquanto o Assembly executa o núcleo aritmético. De início, criamos
primeiramente uma função em C++, como protótipo, para depois passá-la para Assembly:
```c
image_size = img_widht* img_height;
    for(int i = 0; i = image_size - 1; i++){
        color = p_image[i];
        p_histogram[color]++;
    }
return image_size;
```
Quanto ao manejo de bits e espaçamento de memória, foi necessário um design estratégico para iterar sobre tipos diferentes. Utilizamos algumas diretivas como LDRB ( 
B direcionado a 1 byte, 8 bits) para ler pixels e STRH (H de half word, aplicado a 16 bits) para atualizar o histograma. O acesso ao histograma foi projetado com 
deslocamento LSL #1 (isto é, multiplicado por 2), dado que cada uint16_t ocupa 2 bytes.

## 8. Configuração do projeto na IDE (Keil uVision)
* Configurações críticas no Keil:
* Target: Seleção do processador TM4C1294NCPDT.
* C/C++: Definição de níveis de otimização (-Oz para tamanho ou -O0 para debug).
* Asm: Configuração do arquivo .s para utilizar o armasm (Arm Syntax), garantindo que diretivas como PRESERVE8 e AREA fossem interpretadas corretamente.
* Debug: Seleção do driver Stellaris ICDI para comunicação com a placa.

## 9. Teste e depuração
Para testarmos nossa solução, utilizamos o exemplo 0 (image0) fornecida pelo professor. Como esta imagem tem tamanho 4x3, a variável que armazena o retorno da função
principal deveria conter o valor 12.

Além disso, também computamos o tempo de execução do programa com image0, em que foram contabilizados em 1801 clocks. 

![Resultado teste image0](images/img0.jpeg)

Quanto à image1, os resultados atingidos foram:
(Saída do terminal por conexão UART):
```
Iniciando o teste do histograma em Assembly...
Pixels processados: 19200
Tempo de execução: 347185 clocks do processador

--- RESULTADO DO HISTOGRAMA ---

Tom 14: 12 pixels
Tom 15: 15 pixels
Tom 16: 16 pixels
Tom 17: 26 pixels
Tom 18: 5 pixels
Tom 19: 402 pixels
Tom 20: 32 pixels
Tom 21: 9 pixels
Tom 22: 9 pixels
Tom 23: 20 pixels
Tom 24: 18 pixels
Tom 25: 2 pixels
Tom 26: 13 pixels
Tom 27: 16 pixels
Tom 28: 6 pixels
Tom 29: 12 pixels
Tom 30: 15 pixels
Tom 31: 6 pixels
Tom 32: 1 pixels
Tom 33: 2 pixels
Tom 34: 6 pixels
Tom 35: 4 pixels
Tom 36: 2 pixels
Tom 37: 10 pixels
Tom 38: 11 pixels
Tom 39: 7 pixels
Tom 40: 5 pixels
Tom 41: 8 pixels
Tom 42: 15 pixels
Tom 43: 12 pixels
Tom 44: 16 pixels
Tom 45: 13 pixels
Tom 46: 3 pixels
Tom 47: 16 pixels
Tom 48: 28 pixels
Tom 49: 31 pixels
Tom 50: 48 pixels
Tom 51: 50 pixels
Tom 52: 53 pixels

Tom 53: 3 pixels
Tom 54: 50 pixels
Tom 55: 48 pixels
Tom 56: 25 pixels
Tom 57: 21 pixels
Tom 58: 25 pixels
Tom 59: 27 pixels
Tom 61: 17 pixels
Tom 62: 21 pixels
Tom 63: 25 pixels
Tom 64: 23 pixels
Tom 65: 20 pixels
Tom 66: 24 pixels
Tom 67: 2 pixels
Tom 68: 21 pixels
Tom 69: 15 pixels
Tom 70: 23 pixels
Tom 71: 20 pixels
Tom 72: 32 pixels
Tom 73: 21 pixels
Tom 74: 18 pixels
Tom 75: 4 pixels
Tom 76: 15 pixels
Tom 77: 26 pixels
Tom 78: 30 pixels
Tom 79: 18 pixels
Tom 80: 24 pixels
Tom 81: 26 pixels
Tom 82: 1 pixels
Tom 83: 29 pixels
Tom 84: 57 pixels
Tom 85: 63 pixels
Tom 86: 86 pixels
Tom 87: 114 pixels
Tom 88: 113 pixels
Tom 89: 24 pixels
Tom 90: 180 pixels
Tom 91: 150 pixels
Tom 92: 169 pixels
Tom 93: 183 pixels
Tom 94: 177 pixels
Tom 95: 179 pixels
Tom 96: 13 pixels
Tom 97: 218 pixels
Tom 98: 185 pixels
Tom 99: 160 pixels
Tom 100: 187 pixels
Tom 101: 179 pixels
Tom 102: 192 pixels
Tom 103: 14 pixels
Tom 104: 139 pixels
Tom 105: 161 pixels
Tom 106: 131 pixels
Tom 107: 120 pixels
Tom 108: 83 pixels
Tom 109: 84 pixels
Tom 110: 8 pixels
Tom 111: 44 pixels
Tom 112: 52 pixels
Tom 113: 65 pixels
Tom 114: 60 pixels
Tom 115: 75 pixels
Tom 116: 64 pixels
Tom 117: 4 pixels
Tom 118: 69 pixels
Tom 119: 66 pixels
Tom 120: 71 pixels
Tom 121: 69 pixels
Tom 122: 96 pixels
Tom 123: 86 pixels
Tom 124: 13 pixels
Tom 125: 88 pixels
Tom 126: 92 pixels
Tom 127: 78 pixels
Tom 128: 111 pixels
Tom 129: 136 pixels
Tom 130: 123 pixels
Tom 131: 16 pixels
Tom 132: 119 pixels
Tom 133: 131 pixels
Tom 134: 176 pixels
Tom 135: 161 pixels
Tom 136: 195 pixels
Tom 137: 187 pixels
Tom 138: 31 pixels
Tom 139: 222 pixels
Tom 140: 260 pixels
Tom 141: 298 pixels
Tom 142: 265 pixels
Tom 143: 244 pixels
Tom 144: 255 pixels
Tom 145: 38 pixels
Tom 146: 184 pixels
Tom 147: 270 pixels
Tom 148: 272 pixels
Tom 149: 282 pixels
Tom 150: 286 pixels
Tom 151: 325 pixels
Tom 152: 373 pixels
Tom 153: 54 pixels
Tom 154: 267 pixels
Tom 155: 296 pixels
Tom 156: 292 pixels
Tom 157: 311 pixels
Tom 158: 240 pixels
Tom 159: 303 pixels
Tom 160: 43 pixels
Tom 161: 248 pixels
Tom 162: 216 pixels
Tom 163: 216 pixels
Tom 164: 264 pixels
Tom 165: 338 pixels
Tom 166: 258 pixels
Tom 167: 29 pixels
Tom 168: 268 pixels
Tom 169: 257 pixels
Tom 170: 255 pixels
Tom 171: 258 pixels
Tom 172: 283 pixels
Tom 173: 290 pixels
Tom 174: 32 pixels
Tom 175: 198 pixels
Tom 176: 296 pixels
Tom 177: 232 pixels
Tom 178: 210 pixels
Tom 179: 107 pixels
Tom 180: 93 pixels
Tom 181: 11 pixels
Tom 182: 65 pixels
Tom 183: 63 pixels
Tom 184: 73 pixels
Tom 185: 48 pixels
Tom 186: 37 pixels
Tom 187: 42 pixels
Tom 188: 12 pixels
Tom 189: 34 pixels
Tom 190: 28 pixels
Tom 191: 36 pixels
Tom 192: 32 pixels
Tom 193: 29 pixels
Tom 194: 34 pixels
Tom 195: 5 pixels
Tom 196: 41 pixels
Tom 197: 47 pixels
Tom 198: 37 pixels
Tom 199: 38 pixels
Tom 200: 53 pixels
Tom 201: 49 pixels
Tom 202: 5 pixels
Tom 203: 46 pixels
Tom 204: 49 pixels
Tom 205: 42 pixels
Tom 206: 38 pixels
Tom 207: 29 pixels
Tom 208: 33 pixels
Tom 209: 2 pixels
Tom 210: 33 pixels
Tom 211: 39 pixels
Tom 212: 42 pixels
Tom 213: 49 pixels
Tom 214: 72 pixels
Tom 215: 96 pixels
Tom 217: 80 pixels
Tom 218: 40 pixels
Tom 219: 32 pixels
Tom 220: 34 pixels
Tom 221: 22 pixels
Tom 222: 29 pixels
Tom 223: 29 pixels
Tom 224: 2 pixels
Tom 225: 19 pixels
Tom 226: 24 pixels
Tom 227: 22 pixels
Tom 228: 17 pixels
Tom 229: 16 pixels
Tom 230: 16 pixels
Tom 232: 13 pixels
Tom 233: 31 pixels
Tom 234: 38 pixels
Tom 235: 57 pixels
Tom 236: 36 pixels
Tom 237: 14 pixels
Tom 238: 12 pixels
Tom 239: 3 pixels
Tom 240: 4 pixels
Tom 241: 2 pixels
Tom 242: 1 pixels
Tom 243: 2 pixels
Tom 244: 1 pixels
Tom 245: 3 pixels
Tom 250: 1 pixels
Tom 253: 4 pixels
Tom 254: 1 pixels
Tom 255: 2 pixels
```









