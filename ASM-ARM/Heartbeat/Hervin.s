
;Aqui van nuestras constantes, definiciones, etc,
;Ejemplo

;Direcciones relojes
RCC_BASE EQU 0x40023800
RCC_AHB1ENR EQU (RCC_BASE + 0x30)

;Direccion GPIO
;GPIOA_BASE 		EQU 0xA8000000 ; No se debe de modificar
;Estamos usando el GPIO C
GPIOx_BASE 		EQU 0x40020800  ; Direccion de GPIOC
GPIOx_MODER		EQU (GPIOx_BASE)
GPIOx_OTYPER	EQU (GPIOx_BASE + (1 * 4))
GPIOx_OSPEEDR 	EQU (GPIOx_BASE + (2 * 4))
GPIOx_PUTDR		EQU (GPIOx_BASE + (3 * 4))

GPIOx_IDR		EQU (GPIOx_BASE + (4 * 4))
GPIOx_ODR		EQU (GPIOx_BASE + (5 * 4))
GPIOx_BSRR		EQU (GPIOx_BASE + (6 * 4))

led_delay EQU 3333333 * 3
;Area de datos para haer uso de la SRAM
	AREA my_data, DATA, READWRITE
	;La direccion de comienzo es la 0x2000 0000
	;DCW (16 bits), DCD (Double 32 bits), DCQ (64 bits)

;Obligatoriamente nuestro codigo debe llevar un area de codigo

	AREA myCode, CODE, READONLY
	ENTRY
	EXPORT __main

__main
	BL	confRCC
	BL  confGPIOC


loop
	LDR R0,=GPIOx_ODR
	LDR R1,[R0]
	MOVW R2,#0x2000
	EOR R1,R2
	STR R1,[R0]
	BL delay
	B loop
	;B .
;ciclo B ciclo igual a B .

;================= Subrutinas =================
;Configuracion de los relojes
confRCC
	LDR R0,=RCC_AHB1ENR; 0		 00 	  0		  00		0	   0	  0		  0		  0
	LDR R1,[R0]	    ;  GPIOH  RESERVED  GPIOE  RESERVED  GPIOEEN GPIOD  GPIOC   GPIOB   GPIOA
	ORR R1,R1,#0x04  ; 	 0		 00  	  0 	  00		0	   0	  1 	  0		  0
	STR R1,[R0]
	BX LR

;Configuramos del GPIOC
confGPIOC
	;Configuramos el PC13 como salida de proposito general PushPull (pp)
	LDR R0,=GPIOx_MODER
	LDR R1,[R0]
	LDR R2,=0x04000000
	ORR R1,R2
	STR R1,[R0]

	;Configuramos el PC13 como salida de proposito general PushPull (pp)
	LDR R0,=GPIOx_OSPEEDR
	LDR R1,[R0]
	LDR R2,=0x0C000000
	ORR R1,R2
	STR R1,[R0]
	BX LR

delay
	LDR R0,=led_delay
delay1
	SUBS R0,R0,#1
	BNE delay1
	BX LR

	ALIGN
	END
