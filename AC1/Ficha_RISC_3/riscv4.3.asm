.data

array: .word 1, 5, -2, 4

.text

main:
la t0, array
li t1, 4
addi t1, t1, 12

loop:
lw t2, 0(t0)

addi t3, t2, t1

sw t2, 0(t0)
sw t3, 0(t0)

addi t0, t0, 4
addi t1, t1, -4
blt t2, t3, loop

end: