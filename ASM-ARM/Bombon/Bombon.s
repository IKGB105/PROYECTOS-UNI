; - - - - IKGB 03-13-25
    TTL Examen1

    AREA myData, DATA, READWRITE
arrayDes DCB 0, 0, 1, 1, 2, 3, 4, 4, 5, 5, 6, 7, 8 , 9, 10
NuevoVec space 32
    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main
	EOR R4,R4

forouter

	CMP R4, #15
	BEQ ciclo
	LDR R0, =arrayDes
	LDR R5, =NuevoVec
	EOR R3,R3
	ADD R4, R4, #1
	
	
forinner
	CMP R3, #14
	BEQ forouter
	
	LDRB R1,[R0] ;Memoria[0x20000000] --> R1 y ahora R0 = 0x20000000
	LDRB R2, [R0, #1]! ;Memoria[0x20000001] --> R2
	CMP R1, R2
	BLNE swap
	ADD R3,R3, #1
	B forinner
	
swap
	STRB R1,[R5]
	STRB R2, [R5,#1]! ; Si se pone el -1 afuera se resta a la direccion directamente haciendo que quede en loop
	BX LR 

ciclo B ciclo 

	ALIGN 
    END
