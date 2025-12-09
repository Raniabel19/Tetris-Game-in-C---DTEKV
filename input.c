/* This file reads the hardware switch values and converts the into an InputStat structure that represents the current user input.*/

// Author: Soliana Nugusse

#include <stdint.h>   
#include "hw.h"  
#include "input.h" 

/* input, switchar*/

uint32_t sw_read(void)  
{
    return *(volatile uint32_t *)SWITCH_ADDR; 

}

void input_init(void) //intitiering
{
    //
}

InputState input_get_state(void)   
{
    uint32_t sw = sw_read(); 
    InputState s;  // skapar en variabel av typen inputstate
    s.left = (sw & (1 << 0)) != 0; 
    s.right = (sw & (1 << 1)) != 0;
    s.rotate = (sw & (1 << 2)) !=0;
    s.down = (sw & (1 << 3)) !=0;
    s.reset = (sw & (1 << 9)) !=0;
    return s; // returnerar hela inputstate-strukturen

}