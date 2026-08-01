mcro FIRST_MACRO
la VALUE
jmp NEXT
mcroend

mcro SECOND_MACRO
add $1,$2,$3
sub $4,$5,$6
mcroend

MAIN: hlt
FIRST_MACRO
SECOND_MACRO