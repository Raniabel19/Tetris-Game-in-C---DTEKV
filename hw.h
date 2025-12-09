/* This file defines all hardware addresses and constants and declares enable_interrupts so the program can access the hardware*/

// Author: Rania Belkaid & Soliana Nugusse

#ifndef HW_H
#define HW_H

#include <stdint.h>

/* Adresser */

#define VGA_ADDR 0x08000000 
#define SWITCH_ADDR 0x04000010 
#define DISPLAY_ADDR 0x04000050 
#define TIMER_BASE 0x04000020 

#define VGA_WIDTH 320   //X-LED
#define VGA_HEIGHT 240 //Y-LED

/* enable interrupt finns implemnterad i  boot*/
void enable_interrupts(void);  

#endif