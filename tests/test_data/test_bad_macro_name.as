mcro add
    la val1
    jmp NEXT
mcroend

MAIN: add $3,$5,$9
NEXT: hlt
.extern val1
