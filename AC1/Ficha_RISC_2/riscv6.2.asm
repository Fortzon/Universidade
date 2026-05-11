Escreva um programa que guarde o número 0x89abcdef em memória no endereço 0x7fffefe0. Con-
firme se o resultado foi correctamente escrito em memória no painel “Data Segment” e seleccionando
o endereço base “current sp” para mostrar esse endereço.

lui a0, 0x89abc
addi a0, a0, 0xdef

lui a1, 0x7fffe
addi a1, a1, fe0

sw a0. 0(a1)
