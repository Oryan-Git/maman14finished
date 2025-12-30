.entry START
.extern EXT1
MAIN:   lea STR,r2
        mov r2,r3
        prn #5
        jsr START
        stop
START:  mov M1[r1][r2],r4
        add r4,r7
        bne EXT1
        rts
STR:    .string "hello"
M1:     .mat [2][2] 1,2,3,4
