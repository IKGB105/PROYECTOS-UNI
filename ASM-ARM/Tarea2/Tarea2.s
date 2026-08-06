; - - - - IKGB 02-24-25  
    TTL Tarea2

Number EQU 249888567
divisor EQU 2

    AREA myData, DATA, READWRITE
vault SPACE 32
memoria SPACE 32

    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main
	LDR R0, =Number 
	LDR R2, =divisor
	LDR R3, =vault
	LDR R5, =memoria
	EOR R1,R1 
	EOR R4,R4 
	EOR R6,R6 
	
DivisorporResta
	SUB R0, R0, R2
	ADD R1,R1, #1
	CMP R0, R2
	BGE DivisorporResta

	STR R0,[R3,R4]
	ADD	R4, R4, #1
	MOV R0,R1
	EOR R1,R1 
	
	CMP R0,R2       	
	BGE DivisorporResta
	STR R0, [R3, R4]
	BL Almacenar

ciclo B ciclo 

Almacenar
	LDRB R0, [R3,R4]
	STRB R0, [R5,R6]
	SUB R4,R4, #1
	ADD R6,R6, #1
	
	CMP R4, #0
	BGE Almacenar
	BX LR

    END
