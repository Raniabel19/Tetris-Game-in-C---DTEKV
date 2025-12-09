/* this file declares all functions responsible for intializing the VGA display and drawing graphics and text, including rendering the entire tetris game and updating score.*/

#ifndef RENDER_H
#define RENDER_H

#include <stdint.h>

/* VGA-renderingsfunktioner */

void vga_init(void);             
void vga_clear(uint8_t color);    
void vga_draw_rect(int x, int y, int w, int h, uint8_t color);    
void vga_draw_string(int x, int y, const char *s, uint8_t color);  

void update_score_display(uint32_t score);      

void tetris_render(void);            

#endif               