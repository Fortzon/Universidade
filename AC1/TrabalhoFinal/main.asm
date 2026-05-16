# Fontes:
# https://github.com/TheThirdOne/rars/wiki/Environment-Calls
# https://stackoverflow.com/questions/76295871/reading-an-rgb-formatted-file-into-a-buffer-in-riscv-32-bit-assembly


.data 
error_file_open: .string "Erro ao abrir o ficheiro\n"
insert_file_name: .string "Digite o nome do ficheiro: \n"
error_dimensions: .string "Dimensões da imagem inválidas.\n"
error_memory: .string "Erro de memória\n"
error_invalid_function: .string "Erro: Função inválida\n"
error_coordinates_incomplete: .string "Erro de coordenadas incompletas\n"
error_invalid_file_name: .string "Erro: Nome do ficheiro inválido\n"
error_invalid_command: .string "Erro: Comando Inválido\n"

buffer: .byte 0

.text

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
lw a0, 4(sp)
lw a1, 8(sp)
lw a2, 12(sp)
addi sp, sp, 16

end_p:
jalr zero, 0(ra)

############ l ############
l:
addi sp, sp, -48
sw s0, 0(sp)
sw s1, 4(sp)
sw s2, 8(sp)
sw s3, 12(sp)
sw s4, 16(sp)
sw s5, 20(sp)
sw ra, 24(sp)

add s0, zero, zero
add s1, zero, zero
sub s2, a3, a1
bge s2, zero, else_changeSign_dx
sub s2, zero, s2
addi s0, zero, -1
jal zero, end_changeSign_dx
else_changeSign_dx:
ble s2, zero, end_changeSign_dx
addi s0, zero, 1
end_changeSign_dx:

sub s3, a4, a2
bge s3, zero, else_changeSign_dy
sub s3, zero, s3
addi s1, zero, -1
jal zero, end_changeSign_dy
else_changeSign_dy:
ble s3, zero, end_changeSign_dy
addi s1, zero, 1
end_changeSign_dy:
sub s3, zero, s3

add s4, s2, s3
while_l:
sw a0, 28(sp)
sw a1, 32(sp)
sw a2, 36(sp)
sw a3, 40(sp)
sw a4, 44(sp)

mv a3, a5
mv a4, a6
jal ra, p
lw a0, 28(sp)
lw a1, 32(sp)
lw a2, 36(sp)
lw a3, 40(sp)
lw a4, 44(sp)

bne a1, a3, no_break_l
bne a2, a4, no_break_l
jal zero, while_end_l
no_break_l:

slli s5, s4, 1

blt s5, s3, skip_if_dy
add s4, s4, s3
add a1, a1, s0
skip_if_dy:

bgt s5, s2, skip_if_dx
add s4, s4, s2
add a2, a2, s1
skip_if_dx:
jal zero, while_l
while_end_l:

lw s0, 0(sp)
lw s1, 4(sp)
lw s2, 8(sp)
lw s3, 12(sp)
lw s4, 16(sp)
lw s5, 20(sp)
lw ra, 24(sp)
addi sp, sp, 48

jalr zero, 0(ra)

############ r ############
r:
addi sp, sp, -32
sw a0, 0(sp)
sw a1, 4(sp)
sw a2, 8(sp)
sw a3, 12(sp)
sw a4, 16(sp)
sw a5, 20(sp)
sw a6, 24(sp)
sw ra, 28(sp)

lw a4, 8(sp)
jal ra, l

lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 16(sp)
lw a3, 12(sp)
lw a4, 16(sp)
lw a5, 20(sp)
lw a6, 24(sp)
jal ra, l

lw a0, 0(sp)
lw a1, 12(sp)
lw a2, 8(sp)
lw a3, 12(sp)
lw a4, 16(sp)
lw a5, 20(sp)
lw a6, 24(sp)
jal ra, l

lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)
lw a3, 4(sp)
lw a4, 16(sp)
lw a5, 20(sp)
lw a6, 24(sp)
jal ra, l


lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)
lw a3, 12(sp)
lw a4, 16(sp)
lw a5, 20(sp)
lw a6, 24(sp)
lw ra, 28(sp)
addi sp, sp, 32
jalr zero, 0(ra)

############ z ############
addi sp, sp, -32

sw a0, 0(sp)
sw a1, 4(sp)
sw a2, 8(sp)
sw a3, 12(sp)
sw a4, 16(sp)
sw a5, 20(sp)
sw ra, 24(sp)
sw s0, 28(sp)

add s0, zero, zero
addi t0, a3, -1

for_z:
lw t0, 12(sp)
addi t0, t0, -1
bge s0, t0, end_for_z
lw t1, 4(sp)
lw t2, 8(sp)
lw a1, 0(t1)
lw a2, 0(t2)
lw a3, 4(t1)
lw a4, 4(t2)
lw a0, 0(sp)
lw a5, 16(sp)
lw a6, 20(sp)
jal ra, l
lw a1, 4(sp)
lw a2, 8(sp)
addi a1, a1, 4
addi a2, a2, 4
addi s0, s0, 1
sw a1, 4(sp)
sw a2, 8(sp)
jal zero, for_z
end_for_z:

slli t3, s0, 2
sub t1, t1, t3
sub t2, t2, t3
lw a0, 0(sp)
lw a3, 4(sp)
lw a4, 8(sp)
lw a3, 0(t1)
lw a4, 0(t2)
lw a5, 16(sp)
lw a6, 20(sp)
jal ra, l

lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)
lw a3, 12(sp)
lw a4, 16(sp)
lw a5, 20(sp)
lw ra, 24(sp)
lw s0, 28(sp)
addi sp, sp, 32
jalr zero, 0(ra)

############ f ############
f:

addi sp, sp, -52
sw a0, 0(sp)
sw a1, 4(sp)
sw a2, 8(sp)
sw a3, 12(sp)
sw a4, 16(sp)
sw a5, 20(sp)
sw s0, 24(sp)
sw s1, 28(sp)
sw s2, 32(sp)
sw s3, 36(sp)
sw ra, 40(sp)

addi s0, zero, 1
addi s1, zero, 10
addi s2, zero, 35

mv a0, a3
add a1, zero, zero      # flag de ler
addi a7, zero, 1024     # Id de abrir ficheiro
ecall
mv s3, a0

beq a0, zero, error_read_f

add t0, zero, zero
add t1, zero, zero

while_read_f:
mv a0, s3
la a1, buffer      # endereço buffer
addi a2, zero, 1   # Lê 1 char/byte
addi a7, zero, 63  # Id de ler com buffer (é tipo 1 array)
ecall

bne a0, s0, eof
la t2, buffer
lb t3, 0(t2)

bne t3, s1, else_read_f
addi t1, t1, 1
add t0, zero, zero
jal zero, while_read_f
else_read_f:
bne t3, s2, end_if_cardinal_read_F
lw a1, 4(sp)
lw a2, 8(sp)
add a1, a1, t0
add a2, a2, t1
sw t0, 44(sp)
sw t1, 48(sp)

jal ra, p

lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)
lw a3, 12(sp)
lw a4, 16(sp)
lw a5, 20(sp)
lw t0, 44(sp)
lw t1, 48(sp)

end_if_cardinal_read_F:
addi t0, t0, 1

jal zero, while_read_f

error_read_f:

la a0, error_file_open
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall

jal zero, end_f

eof_f:  
mv a0, s3
addi a7, zero, 57       # Id de fechar ficheiro
ecall

end_f:
lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)
lw a3, 12(sp)
lw a4, 16(sp)
lw a5, 20(sp)
lw s0, 24(sp)
lw s1, 28(sp)
lw s2, 32(sp)
lw s3, 36(sp)
lw ra, 40(sp)
lw t0, 44(sp)
lw t1, 48(sp)
addi sp, sp, 52

jalr zero, 0(ra)

############ saveImage ############
saveImage:
addi sp, sp, -36
sw a0, 0(sp)
sw a1, 4(sp)
sw a2, 8(sp)
sw a3, 12(sp)
sw s0, 16(sp)
sw s1, 20(sp)
sw s2, 24(sp)
sw s3, 28(sp)
sw ra, 32(sp)

mv s0, a0
add s1, zero, zero

add a1, zero, zero      # flag de ler
addi a7, zero, 1024     # Id de abrir ficheiro
ecall
mv s2, a0

beq a0, zero, error_read_saveImage

for_saveImage:
lw a2, 8(sp)
bge s1, a2, eof_saveImage

add t0, s0, s1
lb t1, 0(t0)
la a1, buffer        # buffer
sb t1, 0(a1)

mv a0, s0
addi a2, zero, 1      # Lê 1 char/byte
addi a7, zero, 64     # Id de escrever no ficheiro
ecall
lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)
lw a3, 12(sp)

addi a0, s1, 1
mv a1, a3
jal ra, mod
bne a0, zero, not_if_modzero

lw a0, 0(sp)
addi t1, zero, 10 # \n
la, a1, buffer        # buffer
sb t1, 0(a1)
addi a2, zero, 1024   
addi a7, zero, 64     # Id de escrever no ficheiro
ecall
lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)

not_if_modzero:
addi s1, s1, 1

lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)
lw a3, 12(sp)

jal zero, for_saveImage

error_read_saveImage:

la a0, error_file_open
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall

jal zero, end_saveImage

eof_saveImage:  
mv a0, s2
addi a7, zero, 57       # Id de fechar ficheiro
ecall

end_saveImage:
lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)
lw a3, 12(sp)
lw s0, 16(sp)
lw s1, 20(sp)
lw s2, 24(sp)
lw s3, 28(sp)
lw ra, 32(sp)
addi sp, sp, 32

jalr zero, 0(ra)

############ main ############

