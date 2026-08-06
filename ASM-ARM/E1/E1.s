; - - - - IKGB 02-12-25  
    TTL E1

GPIOA_BASE EQU 0x40020000 ;Esto es un ejemplo no es la direccion real del puerto A
    AREA myData, DATA, READWRITE

    AREA myCode, CODE, READONLY
	ENTRY
	EXPORT main

main

    ;Modo de Direccionamiento Inmediato
    ; Yo pongo Mis Intrucicones en MAyusculas
    MOV R0, #0xBABE ; RO 0x0000BABE
	MOV R1, #1234
	;MOV R2, #0b111111111111111010101
	MOVT R0, #0xFEED ; sin modificar el botoom del registro 
	MOV R3, #0x0F000000
	MOVW R3, #0xBEEF
	
	; Opearaciones aritmeticas
	; La suma y resta
	ADD R3,R1, #4000 ;R3 = R1 +4321 Suma inmediato
	ADD R3,R5, #-0x10 ;R4= R3- 16
	ADD R4,R4,R3 ; R4=R4 + R3
	SUB R3, R3, #0x10 ; R3 = R3 - 16
	
	;La multiplicacion y la division
	MOV r0, #0x0A
	MOV R1, #0x02
	MUL R2, R0, R1 ; R2 = Ro*R1
	
	UDIV R2, R2,R1 ;R2 = R2/R1
	MOV R0, #21
	UDIV R2, R0, R1 ;R2 = R0/R1
	
	; Intrucciones logicals
	
	MOV R0, #15
	AND R2, R0, R1 ;R2 = R0 & R1 o R0 AND R1
	ORR R2, R2, #08 ;R2 = R2 | 1000 (Binario)
	EOR R2, R2 ; R2= R2 XOR R2 (Clear)
	
	;Direccionamiento inmediato por registro
	LDR R0,  =GPIOA_BASE ;R0 = GPIOA_BASE=0x40000000
	MOV R1, #0xA
	LDR R1, [R0]
	
	
	

ciclo B ciclo 

    END