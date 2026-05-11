addi a2, zero, zero
add a1, zero, a0
for:
andi a3, a1, 1
srli a1, a1, 1
add a2, a2, a3
bne a1, zero, for

beq zero, zero, end

end:
add a0, zero, a2