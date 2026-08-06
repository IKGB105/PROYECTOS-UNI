; ----------- Iker Garc�a - LCD - 17/10/2024 - Variables -----------
.equ Data = 0x1b ; Port C
.include "M8515def.inc"
; --- Interruptions Config ---
RJMP RESET   ; Reset Handler  
RJMP EXT_INT0   ; IRQ0 Handler  
RJMP EXT_INT1   ; IRQ1 Handler  
RJMP TIM1_CAPT   ; Timer1 Capture Handler  
RJMP TIM1_COMPA   ; Timer1 CompareA Handler  
RJMP TIM1_COMPB   ; Timer1 CompareB Handler  
RJMP TIM1_OVF   ; Timer1 Overflow Handler  
RJMP TIM0_OVF   ; Timer0 Overflow Handler  
RJMP SPI_STC   ; SPI Transfer Complete Handler  
RJMP USART_RXC   ; USART RX Complete Handler  
RJMP USART_UDRE   ; UDR Empty Handler  
RJMP USART_TXC   ; USART TX Complete Handler  
RJMP ANA_COMP  ; Analog Comparator Handler  
RJMP EXT_INT2  ; IRQ2 Handler    (no AT90S8515)  
RJMP TIM0_COMP  ; Timer0 Compare Handler  (no AT90S8515)  
RJMP EE_RDY   ; EEPROM Ready Handler  (no AT90S8515)  
RJMP SPM_RDY   ; Store Program Memory Ready Handler(no AT90S8515) 

; ------ Configuration ------
RESET:
	LDI R16,high(RAMEND)
	OUT SPH,R16   ; Set Stack Pointer to top of RAM
	LDI R16,low(RAMEND) ; Parte baja
	OUT SPL,R16  ; Inicializar la pila
	CLI    ; Disable interrupts 
	
	
	;---- Set Outputs ----
	LDI R17, 0xFF
		OUT DDRC, R17
	LDI R17, 0xC0
		OUT DDRA, R17

	RCALL ACTIVAR_LCD

; ----------- MAIN -----------
MAIN: 
	CBI PORTA,6 
	LDI R17, 0x02 ; Display OFF
	RCALL EN_OUT
	SBI PORTA,6 

	RCALL ANGEL

	LDI R17, ' '
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT

	RCALL ROBERTO

	LDI R17, ' '
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT

	RCALL IKER

	LDI R17, ' '
	RCALL EN_OUT
	LDI R17, ' '

	CBI PORTA,6 
	LDI R17, 0x02 
	RCALL EN_OUT
	SBI PORTA,6 


	RJMP MAIN

;------------- Subrutines ------------- 

ANGEL:

	LDI R17, 'A'
	RCALL EN_OUT
	LDI R17, 'N'
	RCALL EN_OUT
	LDI R17, 'G'
	RCALL EN_OUT
	LDI R17, 'E'
	RCALL EN_OUT
	LDI R17, 'L'
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT

	LDI R17, 'H'
	RCALL EN_OUT
	LDI R17, '.'
	RCALL EN_OUT
	LDI R17, 'G'
	RCALL EN_OUT
	LDI R17, '.'
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT

	LDI R17, '1'
	RCALL EN_OUT
	LDI R17, '0'
	RCALL EN_OUT

	

	RET

ROBERTO:
	

	LDI R17, 'R'
	RCALL EN_OUT
	LDI R17, 'O'
	RCALL EN_OUT
	LDI R17, 'B'
	RCALL EN_OUT
	LDI R17, 'E'
	RCALL EN_OUT
	LDI R17, 'R'
	RCALL EN_OUT

	LDI R17, ' '
	RCALL EN_OUT

	LDI R17, 'L'
	RCALL EN_OUT
	LDI R17, '.'
	RCALL EN_OUT
	LDI R17, 'P'
	RCALL EN_OUT
	LDI R17, '.'
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT

	LDI R17, '1'
	RCALL EN_OUT
	LDI R17, '0'
	RCALL EN_OUT

	RET

IKER:
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT
	
	LDI R17, 'I'
	RCALL EN_OUT
	LDI R17, 'K'
	RCALL EN_OUT
	LDI R17, 'E'
	RCALL EN_OUT
	LDI R17, 'R'
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT

	LDI R17, 'G'
	RCALL EN_OUT
	LDI R17, '.'
	RCALL EN_OUT
	LDI R17, 'B'
	RCALL EN_OUTError: cannot set sck period; please check for usbasp firmware update

	LDI R17, '.'
	RCALL EN_OUT
	LDI R17, ' '
	RCALL EN_OUT

	LDI R17, '1'
	RCALL EN_OUT
	LDI R17, '0'
	RCALL EN_OUT

	RET


ACTIVAR_LCD: ;---- ACTIVAR LCD -----
			CBI PORTC,7 ;Enable 
            CBI PORTC,6 ;
            RCALL DELAY
			RCALL DELAY
			RCALL DELAY


			;Function Set
			LDI R17, 0x38	
			OUT Data, R17
			RCALL EN_OUT
            
			LDI R17, 0x38	
			OUT Data, R17
			RCALL EN_OUT
			
			; Display off control
			LDI R17, 0x08	
			OUT Data, R17
			RCALL EN_OUT
			
			;Display clear
			LDI R17, 0x01	
			OUT Data, R17
			RCALL EN_OUT
			;Entry Mode set 
			LDI R17, 0x07	
			OUT Data, R17
			RCALL EN_OUT
			;Display on control
			LDI R17, 0x0C	
			OUT Data, R17
			RCALL EN_OUT
			
			SBI PORTC, 6 ; 
		RET



EN_OUT: 	
			OUT Data, R17
			SBI PORTC,7 
			RCALL DELAY
			CBI PORTC,7 
			RET

DELAY:
	LDI		R19,157
D2:			LDI		R18,255
D1:			DEC 	R18			;12.2ms
			BRNE	D1	
			DEC		R19
			BRNE 	D2
			RET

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
