.data

HELLO: .string "hello world"

.text

main: 

lui t0, 0x10010 # 1

# auipc t0, 0x0fc10
#
addi t2, zero, 97 # 1
addi t3, zero, 122 # 1
f:
lb t1, 0(t0) # 12
beq t1, zero, end # 12
blt t1, t2, next # 11
blt t3, t1, next # 10
addi t1, t1, -32 # 10
sb t1, 0(t0) # 10

next:
addi t0, t0, 1 #11
beq zero, zero, f # 11

end:

# espaço ocupado de memoria = 52 bytes
# espaço ocupado pela string = 12 bytes
# Demoraria 46 nanossegundos