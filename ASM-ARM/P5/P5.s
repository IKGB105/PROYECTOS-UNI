; -------------- Iker | Das -----------
; ------------ Fixed Point ------------
; ------------- 16/05/2025 ------------
; ------------- Variables -------------
; ---------------- Main ---------------

; ---- Registers Used ----
;R4 iteration
;R5 Float
; r6 log_2(x)=31-clz(x)
; r7 log_10(2)
;R8 10
;r9 

;Q 4.12
Integer  EQU 6
Float    EQU 2
Accuracy EQU 12
SACAME       EQU 0x20001000

	AREA data, DATA, READWRITE
	AREA juve3dstudio,CODE,READONLY
	ENTRY
	EXPORT __main

__main
;    BL      confRCC
    LDR     R9,=Accuracy
    LDR     r0,=Integer
    LDR     r1,=Float
    LDR     r7,=SACAME
    ;BL      JUAN
    BL      xd
    mov     r8,r2 ;max val
    
ciclo
    ; r9 iterations, r8 log(max val) r2 log(x) r6 fractional x r5 val
    SUBS    r9,#1
    BEQ     yasta
	adds 	r1,#0
	beq 	yasta

    lsl     r1,#1
    cmp     r1,r8
    bhs     poner1
	lsl     r6,#1   
	b ciclo
poner1 
    orr r6,#1
	lsl r6,#1
    sub r1,r2

    b ciclo

yasta 
	lsl r0,#Accuracy
	orr r0,r6,r0
    lsr r1, r0, #16     ; get MSB
    strb r1, [r7]
    lsr r1, r0, #8
    strb r1, [r7, #1]
    strb r0, [r7, #2]

	B .

xd
    ldr     r2,=1000
	
otrabes
    cmp     r2, r1 ; r2-r1
    bls     por10
	bx  lr

por10
    ;r2>r1
    lsl     r2, r2, #1      ; r2 = 2x
    add     r2, r2, r2, lsl #2 ; r2 = 2x + (2x << 2) = 2x + 8x = 10x
    b       otrabes

    end