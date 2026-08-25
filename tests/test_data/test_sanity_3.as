; macro and symbol table test

mcro TWOMOVES
move $1,$2
move $3,$4
mcroend

mcro CHANGE
addi $5,5,$5
subi $6,2,$6
mcroend

mcro USEADDR
la DATA1
la WORDS
mcroend

.extern PRINT
.extern INPUT
.entry BEGIN
.entry DATA1
.entry BEGIN

BEGIN: move $0,$0
       TWOMOVES
       CHANGE
       USEADDR
       call INPUT
       bne $5,$6,AGAIN
       jmp AFTER

AGAIN: addi $5,1,$5
       CHANGE
       and $1,$2,$3
       ori $3,10,$4
       call PRINT
       beq $5,$5,AFTER

DATA1: .db 5,10,-5,-10

AFTER: move $10,$10
       TWOMOVES
       lw $1,4,$2
       sw $2,-4,$3
       lh $3,2,$4
       sh $4,-2,$5
       lb $5,1,$6
       sb $6,-1,$7
       jmp DONE

WORDS: .dw 31,-12,50000,-50000
TEXT1: .asciz "macro test"
HALF1: .dh 27056,-27056

DONE:  hlt
