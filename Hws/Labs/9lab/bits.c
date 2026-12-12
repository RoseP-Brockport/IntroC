#include <stdlib.h>
#include <stdio.h>

/*
This function determines if the bit at the specified position is a 1.
If the position is a 1, 1 is returned. 0 otherwise.

Positions start counting at 0.

@param bits the integer (bits) to check
@param position the integer poistion to check

                        sir yes sir i will check my integer poistion hehehehe <3

@return 1 if the bit at position is 1, 0 otherwise
*/
int is_set(unsigned int bits, unsigned int position) {
    
    // i think this is quite elegant and it makes me happy :>
    // watch it break when the tests run :p

    int mask = 1;

    mask <<= (position);
    mask &= bits;
    if(mask){
        return 1;
    }
    else{
        return mask;
    }

}

/*
This function counts and returns the number of bits set to 1. 

DO NOT JUST USE POWER OF 2 LOGIC TO DETERMINE THE ANSWER.
You may make use of is_set to complete this task
You may assume an unsigned integer is 32 bits

@param bits the integer (bits) to check

@return the number of bits set to 1
*/
int count_set(unsigned int bits) {

    // i dont wanna use is_set, i wanna make fucked up code that would make a llm that has been RL fried for tok efficiency proud :>

    // tonight, we channel,,, kernighan's algorithm! wheeeeeee
    int count = 0;
    while(bits > 0){
        bits &= (bits-1);
        //so, this works by the fact that minusing 1 flips all bits right of and including the furthest 1, then bits &= with bits-1 zeros out what has changed, this lets you remove
        // one '1' at a time, every single time until the number is zero and you never have to hit a zero, huh, thats really cool

        count ++;
    }
    return count;

}

/*
This function multiplies or divides by a power of 2.
The result is updated into the bits pointer
If the multiplier is positive, it is multiplication 
If the multiplier is negative, it is division 

The multiplier is the power of 2, so 3 is 2^3, not just 3
Further example, -2 means divide by 2^2, 5 means multiply by 2^5

Division should truncate. Do not worry about handling remainders
from a power of 2 shift operation.

@param p_bits a pointer to the integer (bits) to modify
@param multiplier the power of two to multiple or divide by
*/
void mul_div(unsigned int* p_bits, int multiplier) {

    
    if(multiplier > 0){
        *p_bits <<= multiplier;
    }
    else{
        // there is an error case where int_min will cause undefined behaviour here
        *p_bits >>= (-multiplier);
    }
    return;


}

/*
This function flips a bit at the given position in the bits pointer.

@param p_bits a pointer to the integer (bits) to modify
@param position the poisition to flip the bit at
*/
void flip_bit(unsigned int* p_bits,unsigned int position) {

    
    int i = 1;
    i <<= position;
    *p_bits ^= i;
    return;

}



