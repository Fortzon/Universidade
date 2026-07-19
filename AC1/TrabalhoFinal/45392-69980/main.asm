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
error_invalid_filename: .string "Erro: Nome do ficheiro inválido\n"
error_invalid_command: .string "Erro: Comando Inválido\n"
Image: .string "/home/fortzon/Desktop/Universidade/Universidade/AC1/TrabalhoFinal/resultado.txt" #Trocar a localização porfavor.

buffer: .byte 0
filename: .space 1000
filename2: .space 1000
fileImage: .space 1000
line: .space 1000
.align 2
xn_array: .space 400
yn_array: .space 400

.text

############ main ############
main:

la a0, insert_file_name
addi a1, zero, 1      # flag de informacao
addi a7, zero, 55     # Id de mensagem
ecall

la a0, filename
addi a1, zero, 100      # flag de informacao
addi a7, zero, 8      # Id de ler string
ecall

la t0, filename
add t3, zero, zero
trim_filename_loop:
addi t4, zero, 100
bge t3, t4, open_file_main
lb t1, 0(t0)
beq t1, zero, open_file_main
addi t2, zero, 10
bne t1, t2, next_char_filename
sb zero, 0(t0)
jal zero, open_file_main
next_char_filename:
addi t0, t0, 1
addi t3, t3, 1
jal zero, trim_filename_loop

open_file_main:
la a0, filename
add a1, zero, zero      # flag de ler
addi a7, zero, 1024     # Id de abrir ficheiro
ecall

blt a0, zero, error_read_main
mv s0, a0

la s1, line
add s2, zero, zero

fgets_loop_main:
mv a0, s0
la a1, buffer
addi a2, zero, 1
addi a7, zero, 63
ecall

ble a0, zero, end_main

la t0, buffer
lb t1, 0(t0)

add t2, s1, s2
sb t1, 0(t2)

addi t3, zero, 10
beq t1, t3, line_end_fgets_main

addi s2, s2, 1
jal zero, fgets_loop_main

line_end_fgets_main:
addi s2, s2, 1
add t2, s1, s2
sb zero, 0(t2)

addi sp, sp, -4
sw zero, 0(sp)

la a0, line
mv a1, sp
jal ra, charToInt
mv s3, a0

la a0, line
mv a1, sp
jal ra, charToInt
mv s4, a0

addi sp, sp, 4

ble s3, zero, dimensions_if
ble s4, zero, dimensions_if

mv a0, s3
mv a1, s4
jal ra, sizeImage
mv s5, a0
jal ra, createImage
mv s6, a0
beq a0, zero, image_null

while_main:
la s1, line
add s2, zero, zero

fgets_while_main:
mv a0, s0
la a1, buffer
addi a2, zero, 1
addi a7, zero, 63
ecall

ble a0, zero, close_stack

la t0, buffer
lb t1, 0(t0)

add t2, s1, s2
sb t1, 0(t2)

addi t3, zero, 10
beq t1, t3, line_end_while_fgets_main

addi s2, s2, 1
jal zero, fgets_while_main

line_end_while_fgets_main:
addi s2, s2, 1
add t2, s1, s2
sb zero, 0(t2)

add s7, zero, zero
add s8, zero, zero
add s9, zero, zero
add s10, zero, zero
addi sp, sp, -4
addi t0, zero, 1
sw t0, 0(sp)
lb a0, 0(s1)

addi t0, zero, 112
addi t1, zero, 114
addi t2, zero, 108
addi t3, zero, 122
addi t4, zero, 102
addi t5, zero, 35

beq a0, t0, case_p_main
beq a0, t1, case_r_main
beq a0, t2, case_l_main
beq a0, t3, case_z_main
beq a0, t4, case_f_main
beq a0, t5, case_comment_main
la a0, error_invalid_command
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
addi sp, sp, 4
jal zero, while_main

case_p_main:
mv a0, s1
mv a1, sp
jal ra, charToInt
mv s7, a0

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s8, a0

addi t0, zero, -1
beq s7, t0, not_valid_p_main
beq s8, t0, not_valid_p_main

while_spaces_p:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)
addi t3, zero, 32
bne t2, t3, end_while_spaces_p
addi t0, t0, 1
sw t0, 0(sp)
jal zero, while_spaces_p
end_while_spaces_p:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)

beq t2, zero, valid_p_main
addi t3, zero, 10
beq t2, t3, valid_p_main
addi t3, zero, 35
beq t2, t3, valid_p_main
jal zero, not_valid_p_main

not_valid_p_main:
la a0, error_invalid_function
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_case_general

valid_p_main:
mv a0, s6
mv a1, s7
mv a2, s8
mv a3, s3
mv a4, s4
jal ra, p
jal zero, end_case_general

case_r_main:
mv a0, s1
mv a1, sp
jal ra, charToInt
mv s7, a0

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s8, a0

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s9, a0

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s10, a0

addi t0, zero, -1
beq s7, t0, not_valid_r_main
beq s8, t0, not_valid_r_main
beq s9, t0, not_valid_r_main
beq s10, t0, not_valid_r_main

while_spaces_r:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)
addi t3, zero, 32
bne t2, t3, end_while_spaces_r
addi t0, t0, 1
sw t0, 0(sp)
jal zero, while_spaces_r
end_while_spaces_r:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)

beq t2, zero, valid_r_main
addi t3, zero, 10
beq t2, t3, valid_r_main
addi t3, zero, 35
beq t2, t3, valid_r_main
jal zero, not_valid_r_main

not_valid_r_main:
la a0, error_invalid_function
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_case_general

valid_r_main:
mv a0, s6
mv a1, s7
mv a2, s8
mv a3, s9
mv a4, s10
mv a5, s3
mv a6, s4
jal ra, r
jal zero, end_case_general

case_l_main:
mv a0, s1
mv a1, sp
jal ra, charToInt
mv s7, a0

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s8, a0

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s9, a0

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s10, a0

addi t0, zero, -1
beq s7, t0, not_valid_l_main
beq s8, t0, not_valid_l_main
beq s9, t0, not_valid_l_main
beq s10, t0, not_valid_l_main

while_spaces_l:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)
addi t3, zero, 32
bne t2, t3, end_while_spaces_l
addi t0, t0, 1
sw t0, 0(sp)
jal zero, while_spaces_l
end_while_spaces_l:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)

beq t2, zero, valid_l_main
addi t3, zero, 10
beq t2, t3, valid_l_main
addi t3, zero, 35
beq t2, t3, valid_l_main
jal zero, not_valid_l_main

not_valid_l_main:
la a0, error_invalid_function
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_case_general

valid_l_main:
mv a0, s6
mv a1, s7
mv a2, s8
mv a3, s9
mv a4, s10
mv a5, s3
mv a6, s4
jal ra, l
jal zero, end_case_general

case_z_main:
add s9, zero, zero

while_vert:
addi t0, zero, 100
bge s9, t0, end_while_vert

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s7, a0

blt s7, zero, end_while_vert

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s8, a0

blt s8, zero, error_z_incompleto

slli t1, s9, 2
la t2, xn_array
add t2, t2, t1
sw s7, 0(t2)

la t2, yn_array
add t2, t2, t1
sw s8, 0(t2)

addi s9, s9, 1
jal zero, while_vert

error_z_incompleto:
la a0, error_coordinates_incomplete
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_case_general

end_while_vert:
while_spaces_z:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)
addi t3, zero, 32
bne t2, t3, end_while_spaces_z
addi t0, t0, 1
sw t0, 0(sp)
jal zero, while_spaces_z
end_while_spaces_z:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)

beq t2, zero, valid_z_main
addi t3, zero, 10
beq t2, t3, valid_z_main
addi t3, zero, 35
beq t2, t3, valid_z_main

not_valid_z_main:
la a0, error_invalid_function
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_case_general

valid_z_main:
addi t0, zero, 3
blt s9, t0, end_case_general

mv a0, s6
la a1, xn_array
la a2, yn_array
mv a3, s9
mv a4, s3
mv a5, s4

jal ra, z
jal zero, end_case_general

case_f_main:

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s7, a0

mv a0, s1
mv a1, sp
jal ra, charToInt
mv s8, a0

blt s7, zero, not_valid_f_main
blt s8, zero, not_valid_f_main

while_spaces_f:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)
addi t3, zero, 32
bne t2, t3, end_while_spaces_f
addi t0, t0, 1
sw t0, 0(sp)
jal zero, while_spaces_f

end_while_spaces_f:
add s10, zero, zero
la s9, filename2

while_file_two:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)

beq t2, zero, end_while_file_two
addi t3, zero, 10
beq t2, t3, end_while_file_two
addi t3, zero, 32
beq t2, t3, end_while_file_two
addi t3, zero, 35
beq t2, t3, end_while_file_two

add t4, s9, s10
sb t2, 0(t4)

addi s10, s10, 1
addi t0, t0, 1
sw t0, 0(sp)
jal zero, while_file_two

end_while_file_two:

add t4, s9, s10
sb zero, 0(t4)
lb t0, 0(s9)
bne t0, zero, post_filename_check

la a0, error_invalid_filename
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_case_general

post_filename_check:

while_spaces_f_two:
lw t0, 0(sp)
add t1, s1, t0
lb t2, 0(t1)
addi t3, zero, 32
bne t2, t3, end_while_spaces_f_two
addi t0, t0, 1
sw t0, 0(sp)
jal zero, while_spaces_f_two

end_while_spaces_f_two:
beq t2, zero, valid_f_main
addi t3, zero, 10
beq t2, t3, valid_f_main
addi t3, zero, 35
beq t2, t3, valid_f_main

la a0, error_invalid_function
add a1, zero, zero
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_case_general

not_valid_f_main:

la a0, error_invalid_function
add a1, zero, zero
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_case_general

valid_f_main:
mv a0, s6
mv a1, s7
mv a2, s8
la a3, filename2
mv a4, s3
mv a5, s4

jal ra, f
jal zero, end_case_general

case_comment_main:
jal zero, end_case_general

end_case_general:
addi sp, sp, 4
jal zero, while_main

dimensions_if:
la a0, error_dimensions
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
addi sp, sp, 4
jal zero, end_main

error_read_main:

la a0, error_file_open
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_main

image_null:

la a0, error_memory
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
ecall
jal zero, end_main

close_stack:
addi sp, sp, 4

end_main:
mv a0, s3
mv a1, s4
jal ra, mul
mv t6, a0

mv a0, s6
la a1, Image
mv a2, t6
mv a3, s3
jal ra, saveImage

mv a0, s0
addi a7, zero, 57       # Id de fechar ficheiro
ecall
jal zero, end_code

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
addi sp, sp, -20
sw ra, 0(sp)
sw s0, 4(sp)
sw a1, 8(sp)
sw a0, 12(sp)
sw s1, 16(sp)
lw t0, 0(a1)
add s0, a0, t0
add t1, zero, zero
addi t2, zero, 32 # ' '
addi t3, zero, 44 # ','
addi t4, zero, 48 # '0'
addi t5, zero, 57 # '9'
addi t6, zero, 10
addi s1, zero, 13 # '\r'

while_jump_charToInt:
lb t0, 0(s0)
beq t0, t2, continue_while_jump_charToInt
beq t0, t3, continue_while_jump_charToInt
beq t0, s1, continue_while_jump_charToInt
jal zero, end_while_jump_charToInt

continue_while_jump_charToInt:
addi s0, s0, 1
jal zero, while_jump_charToInt

end_while_jump_charToInt:
blt t0, t4, invalid_num_charToInt
bgt t0, t5, invalid_num_charToInt

num_while_charToInt:
lb t0, 0(s0)
blt t0, t4, num_while_end_charToInt
bgt t0, t5, num_while_end_charToInt
addi sp, sp, -12
sw t0, 4(sp)
sw t4, 8(sp)
mv a0, t1
mv a1, t6
jal ra, mul
mv t1, a0
lw t0, 4(sp)
lw t4, 8(sp)
addi sp, sp, 12
sub t0, t0, t4
add t1, t1, t0
addi s0, s0, 1
jal zero, num_while_charToInt

num_while_end_charToInt:
lw t2, 8(sp)
lw t3, 12(sp)
sub t0, s0, t3
sw t0, 0(t2)
mv a0, t1
jal zero, end_charToInt

invalid_num_charToInt:
lw t2, 8(sp)
lw t3, 12(sp)
sub t0, s0, t3
sw t0, 0(t2)
addi a0, zero, -1

end_charToInt:
lw ra, 0(sp)
lw s0, 4(sp)
lw s1, 16(sp)
addi sp, sp, 20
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
addi sp, sp, -24
sw ra, 0(sp)
sw a0, 4(sp)
sw a1, 8(sp)
sw a2, 12(sp)
sw a3, 16(sp)
sw a4, 20(sp)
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
lw a3, 16(sp)
lw a4, 20(sp)
addi sp, sp, 24

end_p:
jalr zero, 0(ra)

############ l ############
l:
addi sp, sp, -56
sw s0, 0(sp)
sw s1, 4(sp)
sw s2, 8(sp)
sw s3, 12(sp)
sw s4, 16(sp)
sw s5, 20(sp)
sw ra, 24(sp)
sw a5, 48(sp)
sw a6, 52(sp)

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

lw a3, 48(sp)
lw a4, 52(sp)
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
addi sp, sp, 56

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
z:
addi sp, sp, -40

sw a0, 0(sp)
sw a1, 4(sp)
sw a2, 8(sp)
sw a3, 12(sp)
sw a4, 16(sp)
sw a5, 20(sp)
sw ra, 24(sp)
sw s0, 28(sp)
sw s1, 32(sp)
sw s2, 36(sp)

add s0, zero, zero
mv s1, a1
mv s2, a2

for_z:
lw t0, 12(sp)
addi t0, t0, -1
bge s0, t0, end_for_z
lw a1, 0(s1)
lw a2, 0(s2)
lw a3, 4(s1)
lw a4, 4(s2)
lw a0, 0(sp)
lw a5, 16(sp)
lw a6, 20(sp)
jal ra, l
addi s1, s1, 4
addi s2, s2, 4
addi s0, s0, 1
jal zero, for_z
end_for_z:

lw a1, 0(s1)
lw a2, 0(s2)
lw t1, 4(sp)
lw t2, 8(sp)
lw a3, 0(t1)
lw a4, 0(t2)
lw a0, 0(sp)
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
lw s1, 32(sp)
lw s2, 36(sp)
addi sp, sp, 40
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
sw s4, 44(sp)
sw s5, 48(sp)

addi s0, zero, 1
addi s1, zero, 10
addi s2, zero, 35

mv a0, a3
add a1, zero, zero      # flag de ler
addi a7, zero, 1024     # Id de abrir ficheiro
ecall
mv s3, a0

blt a0, zero, error_read_f

add s4, zero, zero
add s5, zero, zero

while_read_f:
mv a0, s3
la a1, buffer      # endereço buffer
addi a2, zero, 1   # Lê 1 char/byte
addi a7, zero, 63  # Id de ler com buffer (é tipo 1 array)
ecall

bne a0, s0, eof_f
la t2, buffer
lb t3, 0(t2)

bne t3, s1, else_read_f
addi s5, s5, 1
add s4, zero, zero
jal zero, while_read_f
else_read_f:
bne t3, s2, end_if_cardinal_read_F
lw a0, 0(sp)
lw a1, 4(sp)
lw a2, 8(sp)
add a1, a1, s4
add a2, a2, s5
lw a3, 16(sp)
lw a4, 20(sp)

jal ra, p

end_if_cardinal_read_F:
addi s4, s4, 1
jal zero, while_read_f

eof_f:  
mv a0, s3
addi a7, zero, 57       # Id de fechar ficheiro
ecall
jal zero, end_f

error_read_f:
la a0, error_file_open
add a1, zero, zero    # flag de erro
addi a7, zero, 55     # Id de mensagem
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
lw s4, 44(sp)
lw s5, 48(sp)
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
mv s3, a1
add s1, zero, zero

mv a0, s3
addi a1, zero, 1        # flag de escrever
addi a7, zero, 1024     # Id de abrir ficheiro
ecall
mv s2, a0

blt a0, zero, error_read_saveImage

for_saveImage:
lw a2, 8(sp)
bge s1, a2, eof_saveImage

add t2, s0, s1
lb t1, 0(t2)
la a1, buffer        # buffer
sb t1, 0(a1)

mv a0, s2
addi a2, zero, 1      # Lê 1 char/byte
addi a7, zero, 64     # Id de escrever no ficheiro
ecall

addi a0, s1, 1
lw a1, 12(sp)
jal ra, mod
bne a0, zero, not_if_modzero

mv a0, s2
addi t1, zero, 10 # \n
la a1, buffer       # buffer
sb t1, 0(a1)
addi a2, zero, 1   
addi a7, zero, 64     # Id de escrever no ficheiro
ecall

not_if_modzero:
addi s1, s1, 1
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

jal zero, end_saveImage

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
addi sp, sp, 36

jalr zero, 0(ra)

end_code:
addi a7, zero, 93 
add a0, zero, zero
ecall
