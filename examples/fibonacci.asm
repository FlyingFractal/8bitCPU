; Fibonacci using X as RAM pointer
        LDX  0x80       ; X = 0x80
        LDIA 0x01       ; A = 1
        LDIB 0x01       ; B = 1

loop:
        STAX            ; RAM[X] <- A
        INX             ; X <- X + 1
        STA  0x8A       ; save A before ADD overwrites it
        ADD             ; A <- A + B
        JC   halt       ; stop on 8-bit overflow
        LDB  0x8A       ; B <- previous A
        JMP  loop

halt:
        HLT

        .org 0x90
seed:   .db 0x01, 0x01