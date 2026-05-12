


############ Multiplicação ############
mul:
add t0, zero, zero
add t1, zero, zero
mul_loop: 
bge t1, a1, mul_end
add t0, t0, a0
addi t1, t1, 1
jal zero, mul_loop
mul_end:

mv a0, t0
jalr zero, 0(ra)

############ Modulo ############
mod:
beq a1, zero, no_mod
mod_loop:
blt a0, a1, mod_end
sub a0, a0, a1
jal zero, mod_loop

mod_end:
jalr zero, 0(ra)

no_mod:
add a0, zero, zero
jalr zero, 0(ra)

############ CharToInt ############
charToInt:
add t1, zero, zero
addi t2, zero, 32 # ' '
addi t3, zero, 44 # ','
addi t4, zero, 48 # '0'
addi t5, zero, 57 # '9'
addi t6, zero, 10

while_jump_charToInt:
lb t0, 0(a0)
beq t0, t2, continue_while_jump_charToInt
beq t0, t3, continue_while_jump_charToInt
jal zero, end_while_jump_charToInt

continue_while_jump_charToInt:
addi a0, a0, 1
jal zero, while_jump_charToInt

end_while_jump_charToInt:
blt t0, t4, invalid_num_charToInt
bgt t0, t5, invalid_num_charToInt

num_while_charToInt:
lb t0, 0(a0)
blt t0, t4, num_while_end_charToInt
bgt t0, t5, num_while_end_charToInt
addi sp, sp, -12
sw a0, 0(sp)
sw t0, 4(sp)
sw ra, 8(sp)
mv a0, t1
mv a1, t6
jal ra, mul
lw a0, 0(sp)
lw t0, 4(sp)
lw ra, 8(sp)
addi sp, sp, 12
sub t0, t0, t4
add t1, a0, t0
addi a0, a0, 1
jal zero, num_while_charToInt

num_while_end_charToInt:
mv a0, 0(t1)
jalr zero, 0(ra)

invalid_num_charToInt:
addi a0, zero, -1
jalr zero, 0(ra)


############ sizeImage ############
sizeImage:
addi sp, sp, -4
sw ra, 0(sp)
jal ra, mul
lw ra, 0(sp)
addi sp, sp, 4
jalr zero, 0(ra)

############ createImage ############
createImage:
addi sp, sp, -12
sw ra, 0(sp)
sw t2, 4(sp)
sw t3, 8(sp)
mv t3, a0
li a7, 9 
ecall
add t0, zero, zero
mv t2, a0
addi t1, zero, 32 # ' '

for_createImage:
bge t0, t3, image_created
add t4, t2, t0
sb t1, 0(t4)
addi t0, t0, 1
jal zero, for_createImage

image_created:
mv a0, t2
lw ra, 0(sp)
lw t2, 4(sp)
lw t3, 8(sp)
addi sp, sp, 12
jalr zero, 0(ra)

############ p ############
p:
blt a1, zero, end_p
bge a1, a3, end_p
blt a2, zero, end_p
bge a2, a4, end_p
addi sp, sp, -16
sw ra, 0(sp)
sw a0, 4(sp)
sw a1, 8(sp)
sw a2, 12(sp)
mv a0, a2
mv a1, a3
jal ra, mul
lw t0, 4(sp)
lw t1, 8(sp)
add t2, a0, t1
add t3, t0, t2
addi t4, zero, 35
sb t4, 0(t3)
lw ra, 0(sp)
addi sp, sp, 16

end_p:
jalr zero, 0(ra)

############ l ############


############ r ############


############ z ############