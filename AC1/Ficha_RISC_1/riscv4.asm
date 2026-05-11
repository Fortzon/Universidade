addi t2, zero, 1
addi t3, zero, 2

beq t0, t3, case2
beq t0, t2, case1
add t1, zero, zero
beq zero, zero, end

case1: addi t1, zero, 10
beq zero, zero, end

case2:addi t1, zero, 15
beq zero, zero, endz

end: