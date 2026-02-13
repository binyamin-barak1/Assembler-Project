MAIN:   mov EXT_LABEL, r3
        add #5, r2
        stop

NUMS:   .data 10, 20, -5
TEXT:   .string "hello"

        .extern EXT_LABEL
        .entry MAIN
        .entry TEXT
