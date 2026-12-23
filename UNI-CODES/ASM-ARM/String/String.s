
    AREA myData, DATA, READWRITE

string DCB "PWM:", 0

    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main
	LDR R10, =string
	EOR R1,R1
	EOR R2,r2
	BL DecomposeString
	B .


DecomposeString
	PUSH{LR}
	LDRB R1, [R10,R2]
	ADD R2, #1
	CMP R1, #0
	BNE 	UART
	
	POP{LR}
	BX LR
	
UART
	B DecomposeString
ciclo B ciclo 

    END
