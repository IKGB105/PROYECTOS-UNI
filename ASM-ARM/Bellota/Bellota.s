; - - - - IKGB 03-13-25
    TTL Bellota

    AREA myData, DATA, READWRITE
arrayDes DCB 0, 0, 1, 5, 7, 11, 15, 15, 17, 99, 124, 176, 201, 215, 215, 240, 245, 255, 255
vecInsert DCB 21, 9, 41, 111, 33
vecAux SPACE 32
    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main
	EOR R4,R4
	ADD R6, #-1

forouter
	CMP R4, #40
	BEQ ciclo
	LDR R0, =arrayDes
	LDR R2, =vecInsert
	LDR R5, =vecAux
	EOR R3,R3
	ADD R4, R4, #1
	ADD R6, R6, #1

forinner
	CMP R3, #25
	BEQ forouter

	LDRB R1,[R0], #1  ;Memoria[0x20000000] --> R1 y ahora R0 = 0x20000000
	LDRB R6, [R2] ;Memoria[0x20000001] --> R2
	CMP R1, R6
	BLLT swap
	
	CMP R1, R6
	BLGT bobo

	ADD R3,R3, #1
	B forinner

swap
	STRB R1,[R5,R3]
	BX LR

bobo
	LDRB R10, [R5, R3]
	STRB R6,[R5,R3]
	ADD R9, R3, #1
	LDRB R11,[R5,R9]
	CMP R6, R11
	STRB R0, [R5, R9]
	CMP R9, #31
	BGE bobo
	BX LR
	

ciclo B ciclo

	ALIGN
    END