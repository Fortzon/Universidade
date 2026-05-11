lui a0, 0x10010
addi a0, a0, 020
addi a1, zero, 1
addi a2, zero, 4

save:
sw a1, 4(a0)
addi a1, a1, 1
addi a0, a0, 4
bne a1, a2, save