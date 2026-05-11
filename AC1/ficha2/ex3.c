int reverse_endianess(unsigned int x) {
    unsigned int a = x << 24;
    unsigned int b = x >> 24;
    unsigned int c = x >> 8;
    unsigned int d = x << 8;
    c = c & 0x0000FF00;
    d = d & 0x00FF0000;
    unsigned int final = b | c | d | a;
    return final;
    
}

#include <stdio.h>
int main() {
    unsigned int x = 0x12345678;
    unsigned int inv = reverse_endianess(x);
    printf("Original: 0x%X\nInverted: 0x%X\n", x, inv);
    return 0;
}