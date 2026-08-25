; combined valid program
mcro CLEARREG
sub $5,$5,$5
mcroend

.entry START
.entry NUMS
.extern PRINT

START: move $1,$2
       CLEARREG
       addi $1,10,$1
       la NUMS
       call PRINT
       bgt $1,$0,LOOP
       jmp END
LOOP:  subi $1,1,$1
       bne $1,$0,LOOP
END:   hlt

NUMS: .db 1,2,3,-1
HALFS: .dh 100,-100
WORDS: .dw 12345,-6789
TEXT: .asciz "assembler test"
