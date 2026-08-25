; checks legal limits and different jump operands

.entry START
.entry BYTEVALS
.extern EXTFUNC

mcro RESET
sub $31,$31,$31
mcroend

START: move $0,$31
       move $31,$0
       add $0,$15,$31
       sub $31,$30,$0
       mvhi $31,$1
       mvlo $0,$30

       addi $31,32767,$0
       addi $0,-32768,$31
       subi $1,0,$2
       andi $2,255,$3
       ori $3,-1,$4
       nori $4,1,$5

       RESET
       bne $0,$31,FORWARD
LOOP:  subi $6,1,$6
       bgt $6,$0,LOOP
       jmp FINISH
FORWARD: beq $1,$1,SAME
         blt $0,$31,SAME
SAME:    call EXTFUNC
         la BYTEVALS
         jmp $4
FINISH:  hlt

BYTEVALS: .db -128,-1,0,1,127
HALFVALS: .dh -32768,-1,0,1,32767
WORDVALS: .dw -2147483648,-1,0,1,2147483647
MSG: .asciz "register and number limits"
