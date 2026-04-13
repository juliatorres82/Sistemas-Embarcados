	PRESERVE8
	THUMB
		
	AREA	|.text|, CODE, READONLY, ALIGN=3
		
	EXPORT GeraPulsos_Assembly
;
; Endereço base do Portal N (AHB) + offset para o pino PN1 (LED1)
; Base do Port N: 0x40064000. Pino 1 é o bit 1 (0x02). Offset = 0x02 << 2 = 0x08.
; Endereço exato = 0x40064008
;
GeraPulsos_Assembly PROC
	LDR R0, =0x40064008  ; Correção: carrega o endereço direto do registrador de dados do PN1
	MOV R1, #0x02        ; liga led
	MOV R2, #0x00        ; desliga led
	LDR R3, =1000        ; contador do loop ; 1000 pulsos

loop_pulso
	STR R1, [R0]       ; pn1 alto (sobe pulso)
	STR R2, [R0]       ; pn1 baixo (desce pulso)
	SUB R3, R3, #1    ; cont-- 
	CMP R3, #0
	BNE loop_pulso     

	BX LR                ; volta para a main.c
	
	ENDP
	ALIGN
	END