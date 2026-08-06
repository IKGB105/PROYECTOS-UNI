TTL HeartBit ;Esto es titulo de nuestro programa

;Direcciones relojes
RCC_BASE EQU 0x40023800
RCC_AHB1ENR EQU (RCC_BASE + 0x30)

;Direccion GPIO
;GPIOA_BASE 		EQU 0xA8000000 ; No se debe de modificar
GPIOA_BASE 		EQU 0x40020000  ; Direccion de GPIOA
GPIOA_MODER		EQU (GPIOx_BASE)
GPIOA_OTYPER	EQU (GPIOx_BASE + (1 * 4))
GPIOA_OSPEEDR 	EQU (GPIOx_BASE + (2 * 4))
GPIOA_PUPDR		EQU (GPIOx_BASE + (3 * 4))

GPIOA_IDR		EQU (GPIOx_BASE + (4 * 4))
GPIOA_ODR		EQU (GPIOx_BASE + (5 * 4))
GPIOA_BSRR		EQU (GPIOx_BASE + (6 * 4))


;Estamos usando el GPIO C
GPIOC_BASE 		EQU 0x40020800  ; Direccion de GPIOC
GPIOC_MODER		EQU (GPIOx_BASE)
GPIOC_OTYPER	EQU (GPIOx_BASE + (1 * 4))
GPIOC_OSPEEDR 	EQU (GPIOx_BASE + (2 * 4))
GPIOC_PUPDR		EQU (GPIOx_BASE + (3 * 4))

GPIOC_IDR		EQU (GPIOx_BASE + (4 * 4))
GPIOC_ODR		EQU (GPIOx_BASE + (5 * 4))
GPIOC_BSRR		EQU (GPIOx_BASE + (6 * 4))

;Exti
EXTI_BASE 		EQU 0x40013C00
EXTI_IMR  		EQU (EXTI_BASE + 0x00)
EXTI_RTSR 		EQU (EXTI_BASE + 0x08)
EXTI_FTSR 		EQU (EXTI_BASE + 0x0C)
EXTI_PR			EQU (EXTI_BASE + 0x14)

;SYSCFG
SYSCFG_BASE 	EQU 0x40013800
SYSCFG_EXTICR1  EQU (SYSCFG_BASE + 0x08)


led_delay EQU 3333333 * 3
;Area de datos para haer uso de la SRAM
	AREA my_data, DATA, READWRITE
	;La direccion de comienzo es la 0x2000 0000
	;DCW (16 bits), DCD (Double 32 bits), DCQ (64 bits)

	AREA myCode, CODE, READONLY
	ENTRY
	EXPORT __main

__main
	BL	confRCC
	BL  confGPIOC
	BL  confEXTI


loop
	LDR R0,=GPIOC_ODR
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
	ORR R1, #0x05
	;Otra forma de hacerlo
	;ORR R1,#(0xC <<23) ; 	 0		 00  	  0 	  00		0	   0	  1 	  0		  0 (5 apartir del bit 0)
	STR R1,[R0]
	BX LR

;Configuramos del GPIOC
confGPIOC
	
	; Lo comente porque ya esta por valor de reset configurado como entrada
	;LDR R0,=GPIOA_MODER
	;LDR R1,[R0]
	;LDR R2,=0x04000000
	;ORR R1,R2
	;TR R1,[R0]
	
	; Configuramos el PA0 como Pull-Down
	LDR R0,=GPIOA_PUPDR
	LDR R1,[R0]
	ORR R1,R1,#0x02
	STR R1,[R0]
	
	;Configuramos el PC13 como salida de proposito general PushPull (pp)
	LDR R0,=GPIOC_MODER
	LDR R1,[R0]
	LDR R2,=0x04000000
	ORR R1,R2
	STR R1,[R0]
	
	;Configuramos el PC13 como salida de proposito general PushPull (pp)
	LDR R0,=GPIOC_OSPEEDR
	LDR R1,[R0]
	LDR R2,=0x0C000000
	ORR R1,R2
	STR R1,[R0]
	BX LR

confEXTI
	;Estamos activando el bit de la EXTI0
	LDR R0, =EXTI_IMR
	LDR R1,[R0] ; 0x00000001
	ORR R1,R1, #0x01
	STR R1,[R0]
	
	;Estamos activando Rising Edge del EXTI0
	LDR R0, =EXTI_RTSR
	LDR R1,[R0] ; 0x00000001
	ORR R1,R1, #0x01
	STR R1,[R0]
	
	BX LR

delay
	LDR R0,=led_delay
delay1
	SUBS R0,R0,#1
	BNE delay1
	BX LR

	ALIGN
	END
