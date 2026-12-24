 ; Get ASP
    .global    __getASP
__getASP:
    MRS R1, CONTROL
    MOV R2, #0x02
    AND R0, R1, R2
    BX LR

; Get Control
    .global    __getControl
__getControl:
    MRS  R0, CONTROL
    BX LR

; Get LR
    .global    __getLR
__getLR:
    MOV  R0, LR
    BX LR

 ; Get MSP
    .global    __getMSP
__getMSP:
    MRS  R0, MSP
    BX LR

; Get PC
    .global    __getPC
__getPC:
    MOV  R0, PC
    BX LR

 ; Get PSP
    .global    __getPSP
__getPSP:
    MRS  R0, PSP
    MOV  R1, R0
    BX LR

; Get R0
    .global    __getR0
__getR0:
    BX LR

; Get R1
    .global    __getR1
__getR1:
    MOV R0,R1
    BX LR

; Get R2
    .global    __getR2
__getR2:
    MOV R0,R2
    BX LR

; Get R3
    .global    __getR3
__getR3:
    MOV R0,R3
    BX LR

; Get R12
    .global    __getR12
__getR12:
    MOV R0,R12
    BX LR

; get SVC
    .global    __getSVC
__getSVC:
    MOV  R1, SP
    ADD  R1, #48
    SUBS R1, #2
    LDR  R1, [R0]
    BX LR

; DSB
    .global    __DSB
__DSB:
    DSB
    BX LR

; ISB
    .global    __ISB
__ISB:
    ISB
    BX LR

; set CONTROL
    .global    __setControl
__setControl:
    MRS  R1, CONTROL            ; Copy Control value
    ORR  R0, R1, R0             ; Control OR Input
    MSR  CONTROL, R0            ; Update Control
    BX LR

; set PSP
    .global    __setPSP
__setPSP:
    ;MOV R0, #8000               ;
    ;MOVT R0, #2000              ;      
    MSR  PSP, R0                 ; Set PSP address
    MOV  R1,  #0x02
    MSR  CONTROL, R1             ; Toggle ASP bit to switch stacks
    ISB                          ; Flash pipeline
    BX LR

; SVC call
    .global    __svc
__svc:
    ;SVC R0
    BX LR

; pop R4 to R11
    .global    __popR4_R11
__popR4_R11:
    POP {R4-R11}
    BX LR

; push R4 to R11
    .global    __pushR4_R11
__pushR4_R11:
    PUSH {R4-R11}               ; Push R4 through R11 onto the stack
    BX LR

; set Stack Pointer
    .global    __setStackPointer
__setStackPointer:
    MOV SP, R0                  ; Set Stack pointer to input
    BX LR

; set Context for an unrun Task I have to test it and make it work lmao. and get to step 10 tomorrow, no music. 
    .global    __setUnrunContext
__setUnrunContext:
    MOV  R1, #0x01000000
    PUSH {R1}
    MOV PC, R0
    PUSH {LR}
    PUSH {R12}
    PUSH {R0-R3}            
    MOVW R8, #0xFFF9
    MOVT R8, #0xFFFF
    PUSH {R8}
    PUSH {R3}
    BX LR

; SVC call 0x01 yield
    .global    __svc01
__svc01:
    SWI #11
    BX LR

; SVC call 0x02 sleep
    .global    __svc02
__svc02:
    SVC #2
    BX LR

; SVC call 0x01 yield
    .global    __svc03
__svc03:
    SVC #3
    BX LR

; SVC call 0x01 yield
    .global    __svc04
__svc04:
    SVC #4
    BX LR

; SVC call 0x01 yield
    .global    __svc05
__svc05:
    SVC #5
    BX LR

; SVC call 0x01 yield
    .global    __svc06
__svc06:
    SVC #6
    BX LR
    