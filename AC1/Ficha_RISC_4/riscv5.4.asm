soma_array:

add t0, zero, zero
add t1, zero, zero

for:
bge t1, a1, end_for
lw t2, 0(a0)
add t0, t0, t2
addi t1, t1, 1
addi a0, a0, 4
jal zero, for
end_for:
mv a0, t0
jalr zero, 0(ra)