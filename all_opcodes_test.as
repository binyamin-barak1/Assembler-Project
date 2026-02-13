MAIN:   mov r1, r2
        cmp r2, EXT1
        add #3, r3
        sub r3, EXT2
        lea TEXT, r4
        clr r5
        not r6
        inc r7
        dec r0
        jmp EXT3
        bne EXT4
        jsr EXT5
        red r1
        prn r2
        rts
        stop

TEXT:   .string "ABC"
DATA:   .data 5, 10, -7

        .extern EXT1
        .extern EXT2
        .extern EXT3
        .extern EXT4
        .extern EXT5

        .entry MAIN
        .entry TEXT
