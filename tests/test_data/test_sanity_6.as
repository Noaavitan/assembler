; full source file in the style of the assignment examples
; code and data are intentionally mixed

mcro GETADDR
la VAL1
jmp NEXT
mcroend

mcro SMALLCALC
add $3,$5,$9
ori $9,-5,$2
mcroend

.entry NEXT
.extern WNUMBER

STR: .asciz "aBcd test"
MAIN: add $3,$5,$9
LOOP: ori $9,-5,$2
      GETADDR
NEXT: move $20,$4
LIST: .db 6,-9,12,-12
      bgt $4,$2,END
      la K
      sw $0,4,$10
      bne $31,$9,LOOP
      call VAL1
      jmp $4
      la WNUMBER

.extern VAL1

HALF: .dh 27056,-27056,0
K: .dw 31,-12,4000,-4000

      SMALLCALC
      addi $1,32767,$2
      subi $2,-32768,$3
      andi $3,255,$4
      nori $4,0,$5
      lb $5,1,$6
      sb $6,-1,$7
      lh $7,2,$8
      sh $8,-2,$9
      lw $9,4,$10

END: hlt
.entry K
