; - - - - IKGB 02-24-25  
    TTL Tarea1

Number EQU 78914561 ;CUANDO USEMOS EQU nO PONEMOS la #
divisor EQU 69

    AREA myData, DATA, READWRITE
vault SPACE 8


    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main
	LDR R0, =Number 
	LDR R2, =divisor
	LDR R3, =vault
	EOR R1,R1 
	
DivisorporResta
	SUB R0, R0, R2
	ADD R1,R1, #1
	
	CMP R0, R2
	BLT Guardar	
    ;CBZ R0, ciclo

	B DivisorporResta

Guardar
	STR R1,[R3,#0]
	STR R0,[R3,#4]	
	

ciclo B ciclo 

    END
