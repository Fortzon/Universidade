jal ra, Collatz

Collatz:
andi t0, a0, 0x001
bne t0, zero, else
srai t0, a0, 1
beq zero, zero, end

else: 
slli t0, a0, 1
add a0, t0, a0
addi a0, t0, 1

end: jalr zero, 0(ra)