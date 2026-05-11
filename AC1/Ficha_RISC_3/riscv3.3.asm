.data

array: .word 1, 5, -2, 4

.text

main:
la t0, array
li t1, 4
addi t3, zero, -100 

loop:
lw t2, 0(t0)
beq t2, zero, end
blt t3, t2, next
add t3, zero, t2

next:
addi t0, t0, 1
beq zero, zero, loop

end: