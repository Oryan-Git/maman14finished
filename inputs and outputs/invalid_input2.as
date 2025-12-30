.entry LOOP
.entry LENGTH
.extern L3
MAIN: mov M2[r2][r7], W
add r2, K
LOOP: jmp HI
prn #-5
sub r1, r4
inc K
mov M2[r3][r3], r3
bne L3
END: stop
STR: .string "abcdef
LENGTH: .data 6, -9, 15
K: .data 22
M1: .mat [2][2] 1, 2, 3, 4, 6, 7, 8
M2: .mat [3][2] 8, 8

