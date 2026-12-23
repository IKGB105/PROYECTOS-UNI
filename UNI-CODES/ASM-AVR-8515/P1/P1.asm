.include "M8515def.inc" 
;DEFINICION DE VARIABLES CON REGISTROS 
.def var1 =r1 ;comentario 
.def var2 =r2 

;VECTOR DE INTERRUPCIONES 
	rjmp RESET ; Reset Handler 
	rjmp EXT_INT0 ; IRQ0 Handler 
	rjmp EXT_INT1 ; IRQ1 Handler 
	rjmp TIM1_CAPT ; Timer1 Capture Handler 
	rjmp TIM1_COMPA ; Timer1 CompareA Handler 
	rjmp TIM1_COMPB ; Timer1 CompareB Handler 
	rjmp TIM1_OVF ; Timer1 Overflow Handler 
	rjmp TIM0_OVF ; Timer0 Overflow Handler 
	rjmp SPI_STC ; SPI Transfer Complete Handler 
	rjmp USART_RXC ; USART RX Complete Handler 
	rjmp USART_UDRE ; UDR Empty Handler 
	rjmp USART_TXC ; USART TX Complete Handler 
	rjmp ANA_COMP ; Analog Comparator Handler 
	rjmp EXT_INT2 ; IRQ2 Handler (no AT90S8515) 
	rjmp TIM0_COMP ; Timer0 Compare Handler (no AT90S8515) 
	rjmp EE_RDY ; EEPROM Ready Handler (no AT90S8515) 
	rjmp SPM_RDY ; Store Program Memory Ready Handler(no AT90S8515) 
	
	;CONFIGURACION Y ARRANQUE DEL SISTEMA 
	RESET: ldi r16,high(RAMEND) 
		out SPH,r16 ; Set Stack Pointer to top of RAM 
		ldi r16,low(RAMEND) ; Parte baja 
		out SPL,r16 ; Inicializar la pila 
		cli ; Disable interrupts 
		;otras inicializaciones 
		ldi r16,0x01
		out DDRA,r16
	
	;PROGRAMA CICLADO PRINCIPAL 
	MAIN: ;aqui van sus rutinas 
	
	ldi r16, 0x01 
	out PORTA, r16
	ldi r16, 0x00 
	out PORTA, r17

	rjmp MAIN ;regresa a MAIN (loop) 
	
	
	;*********************** SUBRUTINAS *********************** 
	BOTONES: 
					ret 
	
	;INTERRUPCIONES 
	
	EXT_INT0: reti ; IRQ0 Handler 
	EXT_INT1: reti ; IRQ1 Handler 
	TIM1_CAPT: reti ; Timer1 Capture Handler 
	TIM1_COMPA: reti ; Timer1 CompareA Handler 
	TIM1_COMPB: reti ; Timer1 CompareB Handler 
	TIM1_OVF: reti ; Timer1 Overflow Handler 
	TIM0_OVF: reti ; Timer0 Overflow Handler 
	SPI_STC: reti ; SPI Transfer Complete Handler 
	USART_RXC: reti ; USART RX Complete Handler 
	USART_UDRE: reti ; UDR Empty Handler 
	USART_TXC: reti ; USART TX Complete Handler 
	ANA_COMP: reti ; Analog Comparator Handler 
	EXT_INT2: reti ; IRQ2 Handler 
	TIM0_COMP: reti ; Timer0 Compare Handler 
	EE_RDY: reti ; EEPROM Ready Handler 
	SPM_RDY: reti ; Store Program Memory Ready Handler
