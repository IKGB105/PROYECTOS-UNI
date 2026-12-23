; - - - - IKGB 02-11-25  
    TTL Transferencia de datos ;Esto es titulo de nuestro programa


    AREA myData, DATA, READWRITE

array DCB 99, 56, 98, 12, 11, 01, 2, 56, 99, 112
Align
bloque SPACE 50
bloque2 FILL 32, 'F'



    AREA myCode, CODE, READONLY
	ENTRY
	EXPORT main

main

	LDR R0, =array
	LDR R1,[R0]
	MOVW R1, #0x1234
	MOVT R1, #0x5678
	LDR R0, =bloque
	STR R1,[R0] ; Almaceno en R1 lo que tiene la direccion de R0 ya que R0 esta apuntando a bloque

ciclo B ciclo 

	; ALIGN
    END