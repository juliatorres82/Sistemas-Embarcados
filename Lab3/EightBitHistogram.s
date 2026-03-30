   PRESERVE8       ; Diz que a pilha está alinhada em 8 bytes (boa prática exigida pela AAPCS)
    THUMB           ; Usa o conjunto de instruções Thumb-2 do Cortex-M4 
    
    AREA |.text|, CODE, READONLY, ALIGN=3
    
    EXPORT EightBitHistogram  ; Torna o label público para o C conseguir enxergar 

EightBitHistogram PROC        ; Início da função 
    
    PUSH {R4-R11} ; Pra não zoar tudo, vamos empilhar esses REGs para construir a função
    ; ----------------------------------------------------
    ; R0 = width
    ; R1 = height
    ; R2 = p_image
    ; R3 = p_histogram
    ; ----------------------------------------------------
    
    ;-----------------------------------------------------
    ; uint32_t image_size = width * height;  
    ;if (image_size > 65536) // Se a imagem for maior que 64kb retorna 0
    ;    return 0;
    ;-----------------------------------------------------
    
    ; R4 = image_size

    MUL R4, R0, R1 ; nesse caso, R4 precisa ser de 32 bits, ent tranquilo
    LDR R5, =65536 ; os 64 kb
    CMP R4, R5       

    BHI erro_tamanho ; se for  maior, vamos retonar 0

    ;-----------------------------------------------------
    ;for (int i=0;i < 256;i++) // 256 pq o vetor vai de 0 a 255 (8 bits)
    ;    p_histogram[i] = 0;
    ;-----------------------------------------------------

    MOV R5,#0   ; nosso contador i
    MOV R6,#256 ; tamanho do vetor
    MOV R7,#0   ; vamos usar o R7 para estar zerando o vetor p_histogram 
    MOV R8, R3  ; vamos fazer uma copia do ponteiro para não perdemos o valor inicial

loop_zerar_vetor:

    STRH R7, [R8], #2    ; como é um vetor de 16 bits, temos que ir de 2 em 2 (bytes). Não podemos esquecer aquele "H"
    ADD R5, R5,#1        ; i++
    CMP R6, R5           ; 256 - i 

    BHI loop_zerar_vetor


    ;-----------------------------------------------------
    ;for (int i=0;i<image_size;i++)
    ;    p_histogram[p_image[i]]++;

    ;return image_size;
    ;-----------------------------------------------------


    MOV R5,#0           ; nosso contador i

loop_histograma:


    LDRB R10, [R2],#1   ; salvamos em R10 o valor de p_image[i]

    ; agora vamos jogar o p_histogram (R3) pro lugar certo:
    ; LDRH lê 16 bits do p_histogram. 
    ; [R3, R10, LSL #1] = R3 + (R10 * 2)      (R3 não é alterado)

    LDRH R11, [R3, R10, LSL #1] ; instrução que o prof. ensinou hoje
    ADD R11, R11,#1             ; agora fizemos "p_histogram[x] = p_histogram[x] + 1"
    STRH R11, [R3,R10,LSL #1]   ; escrevemos no lugar certo isso

    ADD R5, R5,#1

    CMP R4, R5           ; image_size - i 

    BHI loop_histograma

    MOV R0, R4 ; estamos movendo o image_size para o R0, nosso querido retorno

    B fim

erro_tamanho:
    MOV R0, #0

fim:
    ; ----------------------------------------------------
    ; FIM DO SEU CÓDIGO
    ; O valor de retorno (image_size ou 0) DEVE estar em R0
    ; ----------------------------------------------------
    
    POP {R4-R11}

    BX LR           ; Branch and eXchange to Link Register: Volta para quem chamou (o main em C)
    
    ENDP            ; Fim da procedure
    
    END             ; Fim do arquivo