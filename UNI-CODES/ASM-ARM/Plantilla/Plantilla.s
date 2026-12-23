; - - - - IKGB 02-11-25  
    TTL plantilla ;Esto es titulo de nuestro programa

; Aqui van nuestras constantes, definiciones, etc
; Por ejemplo

uno EQU 1 ; Definimos una constante 
;direccion EQU 0x20000100
aux RN 0 ; Le ponemos un alias al registro R0

; UN Area de datos para hacer uso de la SRAM

    AREA myData, DATA, READWRITE
    ;La direccion de comienzo es la 0x20000000
var DCB 10  
array DCB 99, 100, 56, 36, 1, 0, 2, 6, 99, 4 ; Trunca numeros mayores de un byte
string DCB "Hola alumnos!!", 0
pool SPACE 50 ; Nos guarda 50 espacios de un byte con cero
; DCW, DCD, DCQ   16 32 64 respectivamente

; OBLIGATORIAMENTE nuestro codigo debe llevar un area de codigo
    AREA myCode, CODE, READONLY
    ENTRY
    EXPORT main

main

ciclo B ciclo 

    END
