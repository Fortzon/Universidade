max:
blt a1, a0, a_bigger
beq a1, a0, a_bigger
mv a0, a1

a_bigger:
jalr zero, 0(ra)


array_max:
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
sw s1, 8(sp)
lw t0, 0(a0)
addi s1, zero, 1
mv s0, a0
mv a0, t0
for:
bge t1, a1, end_for
lw a1, 4(s0)
jal ra, max
addi s1, s1, 1
addi s0, s0, 4
jal zero, for
end_for:
mv a0, t0
lw ra, 0(sp)
lw s0, 4(sp)
lw s1, 8(sp)
addi sp, sp, 12
jalr zero, 0(ra)