.include "M8515def.inc"
; Declaracion de variables 
;Tiempo del giro
.equ	Temp	=0x60
;Unidades de la velocidad			
.equ	Cent	=0x61
.equ	Dece	=0x62
.equ	Unid	=0x63
.def	En	= r1			
.equ Data = 0x1B ; Port A
.cseg
.org 0

;VECTOR DE INTERRUPCIONES
rjmp RESET ; Reset Handler
rjmp EXT_INT0 ; IRQ0 Handler
rjmp EXT_INT1  ; IRQ1 Handler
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
rjmp EXT_INT2		; IRQ2 Handler						
rjmp TIM0_COMP ; Timer0 Compare Handler (no AT90S8515)
rjmp EE_RDY ; EEPROM Ready Handler (no AT90S8515)
rjmp SPM_RDY ; Store Program Memory Ready Handler(no AT90S8515)

;Inicializacion del sistema 
RESET:  ldi r16,high(RAMEND)
		out SPH,r16 ; Set Stack Pointer to top of RAM
		ldi r16,low(RAMEND) ; Parte baja
		out SPL,r16 ; Inicializar la pila
		cli ; Disable interrupts
		
		;Puertos de salida y entrada 
		ldi	R16,0xFF
		out	DDRB,R16		; Todo el puerto B como salida 
		
		ldi R16, 0x00
		out	DDRD,R16 ;PD2, PD3, PD4, PD5
		ldi R16, 0xFF
		out PORTD,R16; pull-up en D
				
		ldi R16,0x0A;MCUCR = x x x x ISC11 ISC10 ISC01 ISC00 = flancos negativos
		out MCUCR,R16		;0 0 0 0   1     0     1     0

		ldi R16,0b11000000	;GICR = INT1 INT0 INT2 x x x x x
		out GICR,R16		;        1     1    0  0 0 0 0 0
		
		ldi	r21,0x02		
		mov EN, r21

		ldi R16,10			; valor inicial del DELAY
		sts	Temp,R16

		sei					;Activar la mascara I general de interrupciones

		;Pantalla 
		;---- Set Outputs ----
		;LDI R17, 0xFF
		;OUT DDRA, R17
		;LDI R17, 0xC0
		;OUT DDRC, R17

		;rcall ACTIVAR_LCD
			
MAIN: ;aqui van sus rutinas
	;Orientacion motor a pasos 
	RCALL SPIN
	;RCALL PANTALLA

rjmp MAIN 

; Subrutinas
;######## MOTOR #####
; Sentido de giro 
SPIN: Rcall DIRECCION
	  mov r17, EN
	  sbrc r17,0
	  rjmp CW
	  sbrc r17,1
	  rjmp CCW
	  ret

CW: ldi r16, 0x01
M1: out PORTB,R16
	Rcall DELAY
	Rcall DIRECCION
	lsl r16
	brhc M1
	ret

CCW: ldi r16, 0x08
M2: out PORTB,R16
	Rcall DELAY
	Rcall DIRECCION
	lsr r16
	brne M2
	ret

;Evalua la velocidad 
DIRECCION: 	sbis 	pind,4
			rjmp 	LEFT
			sbis 	pind,5
			rjmp 	RIGHT
			sbis 	pind,6
			rjmp 	STOP
			ret
LEFT: 		ldi	r21,0x01		
		  	mov EN, r21
			ret
RIGHT:		ldi	r21,0x02		
		  	mov EN, r21	
			ret
STOP:		ldi	r21,0x00		
		  	mov EN, r21	
			ret


DELAY:		lds		R19,Temp
D3:			ldi		R18,200 ;espectativa de 100ms
				
D2:			ldi		R17,100
D1:			dec		R17			;48.25us
			brne	D1
			dec 	R18			;12.2ms
			brne	D2	
			dec		R19
			brne	D3
			ret

; ###### LCD ######

;Division 
DEVIDE:lds r22, Temp
C1: cpi r22, 100
	brlo C2
	inc r24
	subi r22, 100
	rjmp C1

C2: cpi r22, 10
	brlo C3
	inc r23
	subi r22, 10
	rjmp C2
C3: sts Cent, r24
	sts Dece, r23
	sts Unid, r22
	ret

PANTALLA:LDI R17, 'V'
		RCALL EN_OUT
		LDI R17, 'E'
		RCALL EN_OUT
		LDI R17, 'L'
		RCALL EN_OUT
		LDI R17, ' '
		lds r17, Cent
		subi r17, -30
		RCALL EN_OUT
		lds r17, Dece
		subi r17, -30
		RCALL EN_OUT
		lds r17, Unid
		subi r17, -30
		RCALL EN_OUT
		ret
			
ACTIVAR_LCD: ;---- ACTIVAR LCD -----
			CBI PORTC,7 ;Enable 
            CBI PORTC,6 ;6
            RCALL DELAY_LCD
			RCALL DELAY_LCD
			RCALL DELAY_LCD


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
			LDI R17, 0x076
			OUT Data, R17
			RCALL EN_OUT
			;Display on control
			LDI R17, 0x0C	
			OUT Data, R17
			RCALL EN_OUT
			;Return home
			;LDI R17, 0x02	
			;OUT Data, R17
			;RCALL EN_OUT
			
			SBI PORTC, 6
		RET



EN_OUT: 	
			OUT Data, R17
			SBI PORTC,7 
			RCALL DELAY_LCD
			CBI PORTC,7 
			RET

DELAY_LCD:LDI		R19,200

DD1:	LDI		R18,250

DD2:	DEC 	R18			;12.2ms
		BRNE	DD1	
		DEC		R19
		BRNE 	DD2
		RET


;Interrupciones, giro izquierda derecha y parar.
EXT_INT0: 	lds		R19,Temp	; IRQ0 Handler
			cpi R19, 1
			breq B0;Es cero
			dec		R19
			sts		Temp,R19
			reti				

EXT_INT1: 	lds		R19,Temp	; IRQ1 Handler
			inc		R19
			breq B0;Es cero
			sts		Temp,R19
			reti			
B0: reti
;INTERRUPCIONES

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
EXT_INT2: 	reti; IRQ2 Handler (no AT90S8515)
TIM0_COMP: reti ; Timer0 Compare Handler
EE_RDY: reti ; EEPROM Ready Handler
SPM_RDY: reti ; Store Program Memory Ready Handler
