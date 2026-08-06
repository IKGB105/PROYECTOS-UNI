;Los registros que se pueden cargar inmediatamente
;son r17 - r31

;ldi  = carga inmediata
;tst enciende banderas
;Como cargar datos a un registro 
;Decimal
LDI R17, 16 
;Binario
LDI R17, 0B01001000
;Hexadeximal 
LDI R17,0x65

LDI R17, 6
ADD R16, R17
lDI R17, 0xFF
LDI R16, 1
ADD R16, R17

;Numero negativos 
;Los numeros negativos en binario es 
;El ultimo bit se toma cono el mayor numero negativo 
;y los de mas bits se le suman 
; 1000 = -8   1001= -8+1= 7
;Ejemplo
LDI R17, -128
;
;1000 0000
LDI R17, -1
;1000 0000 + 0111 1111
;   -128   +    127    = -1
;Ejemplo de la bandera N 
ldi R17, -1
tst R17
ldi r17, 255
tst R17
;Overflow
ldi r17, 255
subi r17, -1
tst r17
nop ; 1 ciclo
nop

;sbi 0x17, 0   ; Establece el bit 0 de PORTB

RCALL DELAY

;ldi R16, 20

;cbi 0x18, 0   ; Limpia el bit 0 de PORTB