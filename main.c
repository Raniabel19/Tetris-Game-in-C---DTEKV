#include <stdint.h>
#include "hw.h"
#include "tetris.h"
#include "render.h"
#include "input.h"

void handle_interrupt(unsigned cause)
{
    if (cause == 16) {
        tetris_update();
        tetris_render();

        volatile int *timerControl = (volatile int *)TIMER_BASE;
        *timerControl = 0;
    }
}

void labinit(void)
{
    volatile int *periodL = (int *)0x04000028;
    volatile int *periodH = (int *)0x0400002C;
    volatile int *control = (int *)0x04000024;

    *periodL = (29999999 / 5) & 0xFFFF;
    *periodH = (29999999 / 5) >> 16;
    *control = 0x7;     //startar timer, enable interrupts


    vga_init();
    input_init();
    tetris_init();

    enable_interrupts();
}


int main(void)
{
    labinit();

    while(1) {
        //idelloop
    }
    return 0;
}