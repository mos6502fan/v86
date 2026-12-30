; CALL/RET example: subroutine prints '!'
    CALL print_bang
    HLT

print_bang:
    MOVI AX, 33
    OUT AX
    RET
