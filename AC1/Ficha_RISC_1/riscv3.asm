addi t0, zero, 1
addi t2, zero, 11

blt t2, t0, end
for: addi t0, t0, 1
add t1, t0, t1
bge t2, t0, for

end: