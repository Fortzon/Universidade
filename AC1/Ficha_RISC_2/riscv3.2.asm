add t0, a0, zero
for:
add t0, t0, a0
addi a0, a0, 1

bne a0, a1, for
add a0, zero, t0

# VERSAO DO PROF
#
# addi t0, zero, 0
# add t1, a0, zero
# blt a1, t1, end
# WHILE
# add t0, t0, t1
# addi t1, t1, 1
# bge a1, t1, WHILE
# end:
# add a0, t0, zero