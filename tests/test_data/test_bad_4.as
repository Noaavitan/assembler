; different syntax errors

mcro DOIT
add $1,$2,$3
move $4,$5
mcroend

START: DOIT
       la DATA
       jmp END

1BAD: add $3,$4,$5
BAD!: move $1,$2

DATA: .asciz "hello
VALS: .db 10,abc,30
      .dh 32768
      .dw -2147483649

END: hlt
