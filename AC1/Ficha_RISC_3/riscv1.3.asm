.data

HELLO: .string "hello world"

.text

main: 

la t0, HELLO
addi t2, zero, 97
addi t3, zero, 122
f:
lb t1, 0(t0)
beqz t1, end
blt t1, t2, next
bgt t3, t1, next
addi t1, t1, -32
sb t1, 0(t0)

next:
addi t0, t0, 1
beq zero, zero, f

end: