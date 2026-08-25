; forward and backward labels
START: addi $1,1,$1
       bne $1,$2,FORWARD
BACK:  subi $1,1,$1
       bgt $1,$0,BACK
       jmp DONE
FORWARD: add $1,$2,$3
         beq $1,$2,BACK
DONE: hlt
