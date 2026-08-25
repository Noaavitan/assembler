; general test with commands, labels, data and external symbols

mcro LOADVAL
la NUMBERS
move $1,$2
mcroend

.entry MAIN
.entry NUMBERS
.extern EXTROUT

MAIN: add $3,$5,$9
      sub $9,$3,$2
      and $4,$5,$6
      or $7,$8,$9
      nor $10,$11,$12
      move $13,$14
      mvhi $15,$16
      mvlo $17,$18

      addi $1,12,$2
      subi $2,-7,$3
      andi $3,15,$4
      ori $4,-1,$5
      nori $5,0,$6

      lb $6,1,$7
      sb $7,-1,$8
      lh $8,2,$9
      sh $9,-2,$10
      lw $10,4,$11
      sw $11,-4,$12

      LOADVAL
      bne $1,$2,NEXT
      beq $3,$4,NEXT
      blt $5,$6,BACK
BACK: bgt $7,$0,NEXT
      call EXTROUT
      jmp END
NEXT: add $1,$1,$1
      la TEXT
END:  hlt

NUMBERS: .db 1,-2,3,0,127,-128
HALFS: .dh 100,-100,32767,-32768
WORDS: .dw 1000,-1000,2147483647,-2147483648
TEXT: .asciz "first mixed test"
EMPTY: .asciz ""
