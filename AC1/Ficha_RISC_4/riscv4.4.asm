max:
blt a1, a0, a_bigger
beq a1, a0, a_bigger
mv a0, a1

a_bigger:
jalr zero, 0(ra)

max3:
addi sp, sp, -8
sw ra, 0(sp)
sw a2, 4(sp)
jal ra, max
mv a1, a2
jal ra, max
lw ra, 0(sp)
sw a2, 4(sp)
addi sp, sp, 8
jalr zero, 0(ra)