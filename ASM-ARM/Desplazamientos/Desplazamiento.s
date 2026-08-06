; - - - - IKGB 03-04-25  
    TTL Desplazamiento 
	
    AREA myData, DATA, READWRITE

    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main

	LDR R0, =0x0F0F0F0F
	LSL R1, R0, #2
	LSR R1, R0, #2
	
	MOV R2, #2
	ADD R3,R2, R2, LSR #1 ; R3 =R2 +(R2 <<1) esto es R3= R2*3
	
	ASR R4, R0, #3
	LDR R5, =0xFFFF0000
	ASR R4, R5,#3
	
	; 47 * 1011 = 1000000101
	; 101111

ciclo B ciclo 

	ALIGN
    END