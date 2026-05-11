add t0, a0, zero
for:
srai t1, a0, 1
bne t1, zero, notpair

add t0, t0, a0
addi a0, a0, 1

notpair:
bne a0, a1, for

# VERSÃO DO PROF
# addi t0, zero, 0
# add t1, a0, zero
# blt a1, t1, end
# while:
# andi t2, t1, 1
# bne, zero, impar
# add t0, a0, t1
# impar:
# addi t1, t1, 1
# bge a1, t1, WHILE
# end:
# add a0, t0, zero
#


# VERSÃO DO PROF DA PERGUNTA 5:
# Foram contadas 49 instruções. 
# Demorando 98 nanossegundos, 0,098 microssegundos, 0,000098 milissegundos, 0,000000098 segundos