/* This file defines all the core constants, stat structures, global game state variables, and function protoypes needed for the trtris game logic and rendering.*/

//Author: Rania Belkaid


#ifndef TETRIS_H
#define TETRIS_H

#include <stdint.h>

/* tetris constants */

#define TETRIS_COLS 10       //antal kolumner pa tetris spelplanen, bredden
#define TETRIS_ROWS 20      //antal rader, hojden

#define CELL_SIZE 8            //storleken pa en cell i pixlar
#define P1_OFFSET_X 60         //x-ofsett i pixlar dar seplplanen for spelare 1 borjar
#define BOARD_OFFSET_Y 20      //y-offset i pixlar dar spelplanen borjar

#define SCORE_OFFSET_X (P1_OFFSET_X + TETRIS_COLS * CELL_SIZE + 16)  
#define SCORE_OFFSET_Y (BOARD_OFFSET_Y)       

/* TREE */
#define TREE_AREA_X  SCORE_OFFSET_X       //x-positinen dar trad-omradet borjar *under score    
#define TREE_AREA_Y  (SCORE_OFFSET_Y + 50)     //y positionen dar tradomradet borjar, lite under score-texten
#define TREE_WIDTH  12    
#define TREE_HEIGHT 14     
#define MAX_TREES   20     

/* Tetromino-definitioner */
typedef struct {     
    int8_t x[4];     //x-koordinater for de 4 blocken i en bit i denna rotation 
    int8_t y[4];     // y-koordinationer for de 4 blocken i en bit i denna rotation
} piece_rot_t;       

typedef struct {        
    piece_rot_t rot[4];     //array med 4 rotationer (0, 90, 180, 370 grader)
    uint8_t color;      //fargindex for tetrominon (vilken f'r den ska ritas med)
} tetromino_def_t;     

extern const tetromino_def_t tetrominos[7];
extern uint8_t board[TETRIS_ROWS][TETRIS_COLS];   

extern int  cur_x;     
extern int  cur_y;     //nuvarande y-postionen
extern uint8_t cur_shape; 
extern uint8_t cur_rot;    


extern uint32_t score_p1;  //Spelarens poang 
extern uint32_t lines_p1;  //Antalrader som har rensats.

extern uint8_t game_over;   //Flagga som anger om spelet ar over 

//spel logok

void tetris_init(void);  
void tetris_update(void);  

#endif       //avslutar header for TETRIS_H


