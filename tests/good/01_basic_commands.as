; basic R/I/J commands
MAIN: add $1,$2,$3
      sub $3,$2,$1
      and $4,$5,$6
      or $7,$8,$9
      nor $10,$11,$12
      move $13,$14
      mvhi $15,$16
      mvlo $17,$18
      addi $1,5,$2
      subi $2,-5,$3
      andi $3,7,$4
      ori $4,8,$5
      nori $5,0,$6
      lw $6,4,$7
      sw $7,-4,$8
      lh $8,2,$9
      sh $9,-2,$10
      lb $10,1,$11
      sb $11,-1,$12
      bne $1,$2,NEXT
      beq $1,$2,NEXT
      blt $1,$2,NEXT
      bgt $1,$2,NEXT
      jmp NEXT
NEXT: hlt
