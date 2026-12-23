; - - - - IKGB 02-24-25  
    TTL BubbleSort

    AREA myData, DATA, READWRITE

arrayDes DCB 123, 27, 50, 255, 01, 03, 06, 7, 99, 1 , 0, 35, 120 , 200, 240, 150, 190, 254, 66, 18

    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main
	EOR R4,R4

forouter

	CMP R4, #20
	BEQ ciclo
	LDR R0, =arrayDes
	EOR R3,R3
	ADD R4, R4, #1
	
	
forinner
	CMP R3, #19
	BEQ forouter
	
	LDRB R1,[R0] ;Memoria[0x20000000] --> R1 y ahora R0 = 0x20000000
	LDRB R2, [R0, #1]! ;Memoria[0x20000001] --> R2
	CMP R1, R2
	BLGT swap
	ADD R3,R3, #1
	B forinner
	
swap
	STRB R1,[R0]
	STRB R2, [R0, #-1] ; Si se pone el -1 afuera se resta a la direccion directamente haciendo que quede en loop
	BX LR 

ciclo B ciclo 

	ALIGN 
    END
