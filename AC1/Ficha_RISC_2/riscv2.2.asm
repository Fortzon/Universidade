bge a1, a0, va1
bge a2, a0, va2
add a0, zero, a0
bge zero, zero, end

va1:
bge a2, a1, va2
add a0, zero, a1

va2:
add a0, zero, a2

end:

# PROF VERSION
#
# bge a0, a1,comp
# add a0, a1, zero
# comp:
# bge a0, a2, end
# add a0, a2, zero
# end: