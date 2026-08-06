    AREA myData, DATA, READWRITE

IEEE1 EQU 0x3F7FFF58

    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main
	BL Limpiar
	LDR R0, =IEEE1 
	BL ExponenteDeconstruido
	B .

ExponenteDeconstruido	
	PUSH{LR}
	MOV R4, R0
	AND R4, #0x7F800000
	LSR R4, #23
	CMP R4, #127
	BGT MayorQue
	BLT MenorQue
	BEQ Igual

MayorQue
	SUB R1, R4, #127
	B MantisaMayor
	
	
MenorQue
	RSB R1, R4, #127
	B MantisaMenor
Igual
	; Tiene 0 de parte fraccionaria
	MOV R4, #0
	BX LR

MantisaMayor
	MOV R4, R0
	EOR R7,R7
	LDR R7, =0x007FFFFF
	AND R4, R7
	ORR R4, #0x00800000
	CLZ R5, R4
	ADD R5, #1
	LSL R4, R5
	LSL R4, R1
	POP{LR}
	BX LR

MantisaMenor
	MOV R4, R0
	EOR R7,R7
	LDR R7, =0x007FFFFF
	AND R4, R7
	ORR R4, #0x00800000
	CLZ R5, R4
	LSL R4, R5
	CLZ R5, R4
	SUB R1, #1
	LSR R4, R1
	POP{LR}
	BX LR

Limpiar
	EOR	 R1,R1
	EOR  R2,R2
	EOR  R3,R3
	EOR  R4,R4
	EOR  R5,R5
	EOR  R6,R6
	EOR  R7,R7
	EOR  R8,R8
	EOR  R9,R9
	EOR  R10,R10
	EOR  R11,R11
	EOR  R12,R12 
	BX LR

ciclo B ciclo 

    END
