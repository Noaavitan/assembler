; legal 16-bit immediate boundaries
addi $1,32767,$2
addi $2,-32768,$3
subi $3,0,$4
andi $4,255,$5
ori $5,-1,$6
nori $6,1,$7
hlt
