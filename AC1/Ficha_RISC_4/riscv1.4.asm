max:
blt a1, a0, a_bigger
beq a1, a0, a_bigger
mv a0, a1

a_bigger:
jalr zero, 0(ra)