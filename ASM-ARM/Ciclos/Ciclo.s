; - - - - IKGB 02-11-25  
    TTL ciclo

i RN 0 ;Le damos un mote a R0

    AREA myData, DATA, READWRITE

    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main

	EOR i,i ; Limpia el registro cero
	
ciclofor
	CMP i, #0x0A ;10
	BEQ ciclowhile
	;Instrucciones
	ADD i,i,1
	B ciclofor
	
ciclowhile	
	;instrucciones a ejecutarse
	ADDS i,i, #-1
	BNE ciclowhile


ciclo B ciclo 

    END
