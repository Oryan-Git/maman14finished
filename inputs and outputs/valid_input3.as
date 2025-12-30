STRING:.string "Hello World!"

LENGTH:.data  120 ,-120, 120

    .extern HI

MAIN:        mov r2 ,    r4

        U:   .data  8 ,8  ,     -100 ,    122
;This is a coment, !NV38YV7686V&^&^&%^$&
LOOP1: jmp LOOP2
prn #-5
sub r1    ,      r2
    bne      HI

LOOP2:  inc U


    .entry LOOP1


END: stop

