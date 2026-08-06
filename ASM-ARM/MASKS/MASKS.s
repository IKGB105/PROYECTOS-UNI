; - - - - IKGB 02-26-25  
    TTL MASKS

ContGPIOA_MODER EQU 0xA8000000
ContGPIOA_SPEED EQU 0x0C000000


    AREA myData, DATA, READWRITE

    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main

	LDR R0, =ContGPIOA_MODER
	MOV R1, #0x55 ; 01 01 01 01
	ORR R0, R0, R1
	
	LDR R2, =ContGPIOA_SPEED
	MOV R1, #0xAA ; 10 10 10 10
	ORR R2,R2, R1

ciclo B ciclo 

	ALIGN
    END
