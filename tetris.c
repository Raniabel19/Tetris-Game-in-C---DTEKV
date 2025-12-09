/* This file contains all core tetris game logic, including piece movment, rotation, collision detection, line clearing, scoring and spawing new blocks using a simple random generator*/

//Author: Rania Belkaid


#include <stdint.h>
#include "tetris.h"
#include "render.h"
#include "input.h"

/* enekl rng */
uint32_t rng_state = 1;   //intern variabel som h[ller nuvarande tillstand for slumpgeneratorn

uint32_t rng_next(void)    //funktion som genererar nasta pseudo-slumptal
{
    rng_state = rng_state * 1664525 + 1013904223;   //uppdaterar rng_rng state med en LGG-formel  (linj'r konngurensgenerator)
    return rng_state;            //returnerar det nya slump-tillstandet
}

uint32_t rng_uniform(uint32_t max)    
{
    return rng_next() % max;       
}

const tetromino_def_t tetrominos[7] = {     
    /*I*/
    {
        .rot = {          //initierar rotationerna 
            {{-1, 0, 1, 2}, {0, 0, 0, 0}},    //rotation 0
            {{0, 0, 0, 0}, {-1, 0, 1, 2}},
            {{-1, 0, 1, 2}, {1, 1, 1, 1}},
            {{1, 1, 1, 1}, {-1, 0, 1, 2}}
        },
        .color = 2          //f'rgindex
    },

    /*O*/                             //alla rotationer ser likadana ut f;r o-biten
    {
        .rot = {
            {{0, 1, 0, 1}, {0, 0, 1, 1}},
            {{0, 1, 0, 1}, {0, 0, 1, 1}},
            {{0, 1, 0, 1}, {0, 0, 1, 1}},
            {{0, 1, 0, 1}, {0, 0, 1, 1}},
        },
        .color = 3
    },

    /*T*/
    {
        .rot = {
            {{-1, 0, 1, 0}, {0, 0, 0, 1}},
            {{0, 0, 0, 1}, {-1, 0, 1, 0}},
            {{-1, 0, 1, 0}, {0, 0, 0, -1}},
            {{0, 0, 0, -1}, {-1, 0, 1, 0}}
        },
        .color = 4 
    },

    /* L */
    {
        .rot = {
            {{-1, 0, 1, 1}, {0, 0, 0, 1}},
            {{0, 0, 0, 1}, {-1, 0, 1, 1}},
            {{-1, -1, 0, 1}, {-1, 0, 0, 0}},
            {{-1, 0, 0, 1}, {-1, -1, 0, 1}}

        },
        .color = 5
    },

    /*J*/
    {
        .rot = {
            {{-1, 0, 1, -1}, {0, 0, 0, 1}},
            {{0, 0, 0, 1}, {-1, 0, 1, -1}}, 
            {{-1, 1, 0, 1}, {-1, -1, 0, 0}},
            {{-1, 0, 0, 0}, {1, -1, 0, 1}}
        },
        .color = 6
    },

    /*S*/
    {
        .rot = {
            {{0, 1, -1, 0}, {0, 0, 1, 1}},
            {{0, 0, 1, 1}, {-1, 0, 0, 1}},
            {{0, 1, -1, 0}, {-1, -1, 0, 0}},
            {{-1, -1, 0, 0}, {-1, 0, 0, 1}}
        },
        .color = 7
    }, 

    /*Z*/
    {
        .rot = {
            {{-1, 0, 0, 1}, {0, 0, 1, 1}},
            {{1, 1, 0, 0}, {-1, 0, 0, 1}},
            {{-1, 0, 0, 1}, {-1, -1, 0, 0}},
            {{0, 0, -1, -1}, {-1, 0, 0, 1}}
        }, 
        .color = 8
    }

};


/* spelstate */

uint8_t board[TETRIS_ROWS][TETRIS_COLS];       

int  cur_x;     
int  cur_y;     
uint8_t cur_shape; 
uint8_t cur_rot;   

uint32_t score_p1 = 0;  
uint32_t lines_p1 = 0;  

uint8_t game_over = 0;   
int prev_rotate = 0;     


/* logik */

int collide(int nx, int ny, uint8_t nshape, uint8_t nrot)    
{
    const tetromino_def_t *t = &tetrominos[nshape];    
    const piece_rot_t *r = &t->rot[nrot];             

    for (int i = 0; i < 4; ++i) {                     
        int x = nx + r->x[i];                        
        int y = ny + r->y[i];                        

        if (x < 0 || x >= TETRIS_COLS || y >= TETRIS_ROWS) {     
            return 1;                                         
        }
        if (y >= 0 && board[y][x] != 0) {                   
            return 1;                                       
        }

    }
    return 0;                        
}

void lock_piece(void)               
{
    const tetromino_def_t *t = &tetrominos[cur_shape];       
    const piece_rot_t *r = &t->rot[cur_rot];                 


    for (int i = 0; i < 4; ++i){             
        int x = cur_x + r->x[i];            
        int y = cur_y + r->y[i];            
        if (y >= 0 && y < TETRIS_ROWS &&     
            x >= 0 && x < TETRIS_COLS) {      
                board[y][x] = t->color;     
        }
    }
}

void clear_lines(void)                      
{
    int lines_now = 0;                     
    int r = TETRIS_ROWS - 1;                
    while (r >= 0) {                        
        int full = 1;                       
        for (int c = 0; c < TETRIS_COLS; ++c) {     
            if (board[r][c] == 0){               
                full = 0;    
                break;       
            }

        }
        if (full) {        
            lines_now++;   
            for (int rr = r; rr > 0; --rr) {        
                for (int c = 0; c < TETRIS_COLS; ++c) {
                    board[rr][c] = board[rr -1][c];        //kopierar raden ovanfor nedat
                }

            }
            for (int c = 0; c < TETRIS_COLS; ++c) {      //tommer oversta raden nedat
                board[0][c] = 0;                         

            } 
        } else {
            r--;
        }
                 
            
    }

    if (lines_now > 0) {                    //om vi rensade minst en rad
        lines_p1 += (uint32_t)lines_now;    //upptaderar totala anatal rade
        score_p1 += 100 * (uint32_t)lines_now;   //ger 100 poang per rensad rad
        update_score_display(score_p1);          //upptaderar poangvisningen pa skarmen

    }
}

void spawn_piece(void)      //skapar en ny aktiv tetromino
{
    cur_shape = (uint8_t)rng_uniform(7);       //valjer slumpmassig bit (0-6)
    cur_rot  = 0;      //startar med rotation 0
    cur_x  = TETRIS_COLS / 2;              //satter x-position ungefar i mitten
    cur_y  = 0;                            //startar hogst upp pa spelplanen
    
    if (collide(cur_x, cur_y, cur_shape, cur_rot))      //kollar om den nya biten krockar direkt
    {
        game_over = 1;            //om ja: spelet ar over
    }
}

void tetris_init(void)         
{ 
    for (int r = 0; r < TETRIS_ROWS; ++r) {    //loopar igenom alla rader
        for (int c = 0; c < TETRIS_COLS; ++c) {   //loopar igenom alla kolumner
            board[r][c] = 0;                      //satter alla celler pa spelplanen till tomma 

        }
    }

    score_p1 = 0;        //nolstaller poangen
    lines_p1 = 0;        
    game_over = 0;        //spelet ar inte over vid start
    rng_state = 1;        

    update_score_display(score_p1);             //Upptaderar score display till 0

    spawn_piece();                //skapar f;rsta tetrominon
}

void tetris_update(void)           //uppdtaerar spelets logik en gang per frame
{
    if (game_over)             
    return;                     

    static uint32_t frame = 0;       //raknare som haller koll pa antal frames
    frame++;                   

    InputState in = input_get_state();         //laser aktuell input fran switchar
    if (in.reset) {
        tetris_init();   // starta om spelet helt
        return;          // hoppa över resten av logiken denna frame
    }

    if (in.left && !collide(cur_x - 1, cur_y, cur_shape, cur_rot))    //om vanster ar nedtryckt och ingen kollission...
        cur_x--;                 

    if (in.right && !collide(cur_x + 1, cur_y, cur_shape, cur_rot))   //om hoger ar nedtryckt och ingen kollision
        cur_x++;              // flyttar biten ett steg at hoger


    if (in.rotate && !prev_rotate) {                //om rotate  ar nedryckt NU men var inte nedtryckt forra frame
        uint8_t nr = (uint8_t)((cur_rot + 1) & 3);       
        if (!collide(cur_x, cur_y, cur_shape, nr))        //kollar om rotationenskulle krocka
        {
            cur_rot = nr;                           
        }

    }
    if (in.rotate != 0) {               
        prev_rotate = 1;
    } else {
        prev_rotate = 0;
    }

    int gravity = 0;                     
    if ((frame % 12) == 0)               // var 12:e frame aktiveras gravitationen
        gravity = 1;                   

    if (in.down)                      
        gravity = 1;                  

    if (gravity) {                    //om biten ska falla denna frame
        if (!collide(cur_x,cur_y + 1, cur_shape, cur_rot))   //om ingen kollision under biten
        {
            cur_y++;              //flytta biten nedat
        } else {               //annars:  biten kan inte falla langre
            lock_piece();          
            clear_lines();           
            score_p1 += 10;        //ge lite extra poang for placerad bit
            update_score_display(score_p1);     //uppdatera poangvisningen


            for (int c = 0; c < TETRIS_COLS; ++c) {    //kolla om det finns block i oversta raden. 
                if (board[0][c] != 0)  {              
                    game_over = 1;                  
                    break;                         

                }

            }

            if (!game_over) {                // om spelet inte ar over
                spawn_piece();               // skapa en ny fallande bit
            }

        }

    }
}