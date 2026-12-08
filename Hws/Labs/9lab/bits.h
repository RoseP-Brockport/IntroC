#ifndef BITS_H
#define BITS_H

extern int is_set(unsigned int bits, unsigned int position);
extern int count_set(unsigned int bits);
extern void mul_div(unsigned int* p_bits, int multiplier);
extern void flip_bit(unsigned int* p_bits,unsigned int position);

#endif