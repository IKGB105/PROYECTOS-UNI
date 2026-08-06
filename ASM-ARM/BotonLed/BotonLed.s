	TTL boton_led ;Esto es el titulo de nuestro programa 
	
;Aqui van nuestras constantes, definiciones, etc por ejemplo 
;Un area de datos para hacer uso de la SRAM
;DIRECCIONES RELOJES 
RCC_BASE		EQU 	0X40023800
RCC_AHB1ENR		EQU		(RCC_BASE + 0X30)


;DIRECCIONES GPIO
GPIOC_BASE 		EQU  	0x40020800
;REGISTROS DE CONFIGURACION	
GPIOC_MODER 	EQU   (GPIOC_BASE + 0X00)
GPIOC_OTYPER	EQU   (GPIOC_BASE + 0X04)
GPIOC_OSPEEDR	EQU   (GPIOC_BASE + 0X08)
GPIOC_PUPDR		EQU   (GPIOC_BASE + 0X0C)
;REGISTROS DE COMUNICACION   
GPIOC_IDR		EQU   (GPIOC_BASE + 0X10)
GPIOC_ODR		EQU   (GPIOC_BASE + 0X14)
GPIOC_BSRR		EQU   (GPIOC_BASE + 0X18)
	
led_delay		EQU   33333
	
	AREA myData, DATA, READWRITE
	;La direccion de comienzo es la 0x20000000 

	
;Obligatoriamente nuestro codigo debe llevar un area de codigo 
	AREA myCode, CODE, READONLY 
	ENTRY 
	EXPORT __main
		
__main
	
	BL	confRCC
	BL  confGPIOC
	MOV R2,#0X2000
	EOR R3,R3
	
loop
	LDR R0,=GPIOC_IDR
	LDR R1,[R0]			;polling 
	AND R1,#0X4000    ;0010 0000 0000 0000
	CMP R1,#0X4000
	BNE presion
	
	
	;Apagado del led 
	LDR R0, =GPIOC_ODR
	LDR R1,[R0] ;Polling 
	ORR R1,R2
	STR R1,[R0]
	B loop 
	
presion 
	LDR R0,=GPIOC_ODR
	LDR R1,[R0]      ;Polling 
	AND R1,R3        
	STR R1,[R0]
	B loop 
ciclo  B ciclo 
;ciclo 
;   B ciclo
	;LDR R1,[R0]
	
	
;Subrutinas
;Configuracion de los relojes 
confRCC
	LDR R0,=RCC_AHB1ENR ;     0       00       0      0     0      0      0
	LDR R1,[R0]			;	GPIOH	RESERVE  GPIOE	GPIOD GPIOC  GPIOB  GPIOA
	ORR R1,R1,#0X04		;	 0        00       0      0     1      0      0
	STR R1,[R0]
	BX LR
;CONFIGUACIONES DE LOS GPIO	
confGPIOC
	;Configuramos el PC13 como salida de proposito general PushPull
	LDR R0,=GPIOC_MODER
	LDR R1,[R0]			;0000 0100 0000 0000 0000 0000 0000 0000
	LDR R2,=0X04000000
	ORR R1,R1,R2
	STR R1,[R0]

	;Configuramos el PC13 a maxima velocidad 
	LDR R0,=GPIOC_OSPEEDR
	LDR R1,[R0]			;0000 1100 0000 0000 0000 0000 0000 0000
	LDR R2,=0X0C000000
	ORR R1,R1,R2
	STR R1,[R0]
	
	BX LR   
	
	
	ALIGN
	END