max:
blt a1, a0, a_bigger
beq a1, a0, a_bigger
mv a0, a1

a_bigger:
jalr zero, 0(ra)

abs:
sub a1, zero, a0
addi sp, sp, -4
sw ra, 0(sp)
jal ra, max
lw ra, 0(sp)
addi sp, sp, 4
jalr zero, 0(ra)
