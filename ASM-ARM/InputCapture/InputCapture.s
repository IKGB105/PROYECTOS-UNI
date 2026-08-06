TTL PWM ;Esto es titulo de nuestro programa 

;Aqui van nuestras constantes, definiciones, etc, 
;Ejemplo

;Direcciones relojes

;Direcciones TIM
TIM2_BASE	EQU		0x40000000
TIM2_CR1	EQU		(TIM2_BASE + 0x00)
TIM2_SR		EQU		(TIM2_BASE + 0x10)
;
TIM2_CCMR1  EQU		(TIM2_BASE + 0x18)
;
TIM2_CCER  EQU		(TIM2_BASE + 0x20)

TIM2_CNT	EQU		(TIM2_BASE + 0x24)
TIM2_PSC	EQU		(TIM2_BASE + 0x28)
TIM2_ARR	EQU		(TIM2_BASE + 0x2C)
TIM2_CCR1 	EQU		(TIM2_BASE + 0x34)

RCC_BASE 		EQU 0x40023800
RCC_AHB1ENR 	EQU (RCC_BASE + 0x30)
RCC_APB1ENR		EQU (RCC_BASE + 0x40)
RCC_APB2ENR		EQU (RCC_BASE + 0x44)
	

GPIOA_BASE 		EQU 0x40020000  ; Direccion de GPIOA
GPIOA_MODER		EQU (GPIOA_BASE)
GPIOA_OTYPER	EQU (GPIOA_BASE + (1 * 4))
GPIOA_OSPEEDR 	EQU (GPIOA_BASE + (2 * 4))
GPIOA_PUPDR		EQU (GPIOA_BASE + (3 * 4))
GPIOA_IDR		EQU (GPIOA_BASE + (4 * 4))
GPIOA_ODR		EQU (GPIOA_BASE + (5 * 4))	
GPIOA_BSRR		EQU (GPIOA_BASE + (6 * 4))
GPIOA_AFRL      EQU (GPIOA_BASE + 0x20)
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
	BL  confGPIOA
	BL	conTIM
	
loop
	LDR 	R0,=TIM2_SR	
	LDR 	R1,[R0]
	TST 	R1,#(1 << 1)
	BEQ loop
	
	LDR 	R0,=TIM2_CCR1
	LDR 	R2, [R0]
	
	;Aqui ustedes deciden que hacen con esa cuenta
	
	;Limpiar la bandera
	LDR 	R0,=TIM2_SR	
	MOV 	R1, #0x2
	STR		R1,[R0]

	B loop
;ciclo B ciclo igual a B .

;================= Subrutinas =================

confRCC ;Configuracion de los relojes 
	LDR R0,=RCC_AHB1ENR		;    0		 00 	  0		  00		0	   0	  0		  0		  0
	LDR R1,[R0]	    		;  GPIOH  RESERVED  GPIOE  RESERVED  GPIOEEN GPIOD  GPIOC   GPIOB   GPIOA
	ORR R1,#0x01  	; 	 0		 00  	  0 	  00		0	   0	  0 	  0		  0       1
	;ORR R1,R1,#0x05
	STR R1,[R0]
	
	
	LDR R0,=RCC_APB1ENR		;    0		 00 	  0		  00		0	   0	  0		  0		  0
	LDR R1,[R0]	    		;  GPIOH  RESERVED  GPIOE  RESERVED  GPIOEEN GPIOD  GPIOC   GPIOB   GPIOA
	ORR R1,#(1<<0)		  	; 	 0		 00  	  0 	  00		0	   0	  0 	  0		  1
	STR R1,[R0]
	
	BX LR
	
;Configuramos del GPIOC
confGPIOA
    ;Configuramos el PA0 como funcion alterna 
	LDR R0,=GPIOA_MODER
	LDR R1,[R0]
	LDR R2,=0x00000002
	ORR R1,R2  
	STR R1,[R0]
	
	LDR R0,=GPIOA_OSPEEDR
	LDR R1,[R0]
	LDR R2,=0x03
	ORR R1,R2  
	STR R1,[R0]
	
    ; Configuramos el La fucnion alterna en AFRL del TIM2
    LDR R0,=GPIOA_AFRL
	LDR R1,[R0]
	ORR R1,#(1 << 0)
	STR R1,[R0]

	BX LR
	

conTIM
	LDR 	R0,= TIM2_PSC
	MOVW	R1,#999			;TIM_Prescaler --> (1000-1)
	STR 	R1,[R0]
	
	LDR 	R0,= TIM2_ARR
	MOVW	R1,#23999		;TIM_Period --> (24000-1)
	STR 	R1,[R0]
	
;    LDR 	R0,= TIM2_CCR1
;	MOVW	R1,#19199 	;Tim_PWM  -->(4800 -1 )Para un DC de 20% 		
;	STR 	R1,[R0]		;Tim_PWM  -->(19200 -1 )Para un DC de 80%
	
	;	Activamos el canal 1 en modo input capture 
    LDR 	R0,=TIM2_CCMR1
    LDR		R1,[R0]
	ORR		R1,#0x02	
	STR 	R1,[R0]

	LDR 	R0,= TIM2_CR1
	LDR		R1,[R0]
	ORR		R1,#0x81		
	STR 	R1,[R0]
	
    LDR 	R0,= TIM2_CCER
	LDR		R1,[R0]
	ORR		R1,#(1 << 0)		
	STR 	R1,[R0]
	
	BX	LR	

	ALIGN
	END