/* This file handles all VGA rendering for the trtris game, including drawing, pixels, shapes, text, score displays, trees and the complete game screen*/


#include <stdint.h>
#include "hw.h"
#include "tetris.h"
#include "render.h"

/* VGA + Font */
//Author: Rania Belkaid 

// ENKEL 6X8-FONT FOR SIFFROR 0-9 (1 BIT PER PIXEL)
const uint8_t font_digits[10][8] = {
    /* 0 */
    {0x1E, 0x21, 0x23, 0x25, 0x29, 0x31, 0x21, 0x1E},
    /* 1 */
    {0x0C, 0x14, 0x04, 0x04, 0x04, 0x04, 0x04, 0x1F},
    /* 2 */
    {0x1E, 0x21, 0x01, 0x02, 0x04, 0x08, 0x10, 0x3F},
    /* 3 */
    {0x1E, 0x21, 0x01, 0x0E, 0x01, 0x01, 0x21, 0x1E},
    /* 4 */
    {0x02, 0x06, 0x0A, 0x12, 0x22, 0x3F, 0x02, 0x02},
    /* 5 */
    {0x3F, 0x20, 0x20, 0x3E, 0x01, 0x01, 0x21, 0x1E},
    /* 6 */
    {0x1E, 0x21, 0x20, 0x3E, 0x21, 0x21, 0x21, 0x1E},
    /* 7 */
    {0x3F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x20}, 
    /* 8 */
    {0x1E, 0x21, 0x21, 0x1E, 0x21, 0x21, 0x21, 0x1E},
    /* 9 */
    {0x1E, 0x21, 0x21, 0x1F, 0x01, 0x01, 0x21, 0x1E}
};

//6x8 font for bostaverna i score:
const uint8_t font_letter_S[8] = {0x1F, 0x20, 0x20, 0x1E, 0x01, 0x01, 0x3E, 0x00};
const uint8_t font_letter_C[8] = {0x1E, 0x21, 0x20, 0x20, 0x20, 0x21, 0x1E, 0x00};
const uint8_t font_letter_O2[8] = {0x1E, 0x21, 0x21, 0x21, 0x21, 0x21, 0x1E, 0x00};
const uint8_t font_letter_R2[8] = {0x3E, 0x21, 0x21, 0x3E, 0x28, 0x24, 0x22, 0x00};
const uint8_t font_letter_E2[8] = {0x3F, 0x20, 0x20, 0x3E, 0x20, 0x20, 0x3F, 0x00};
const uint8_t font_letter_COLON[8] = {0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x0C, 0x00, 0x00};

volatile uint8_t *VGA = (volatile uint8_t *)VGA_ADDR;     //pekare till vga-minnet
uint8_t backbuffer[VGA_WIDTH * VGA_HEIGHT];   


//FYLLER HELA SKARMEN MED EN FARG
void vga_clear(uint8_t color)      
{
    for (int y = 0; y < VGA_HEIGHT; ++y) {     
        for (int x = 0; x < VGA_WIDTH; ++x) {   
            backbuffer[y * VGA_WIDTH + x] = color;     
        }
    }
}

//initierar vga gwnom att rensa skarmen
void vga_init(void)    //funktionen som intierar vga-systemet
{
    vga_clear(0);     //rensar skarmen genom fylla backbuffer med farg 0 svart
}
//rita en pixel om den ligger inom skarmen

void vga_draw_pixel(int x, int y, uint8_t color)     //funktionen som ritar en pixel i backbuffer om koordination ar inom granser
{
    if (x < 0 || x >= VGA_WIDTH ||       
        y < 0 || y >= VGA_HEIGHT)        
        return;                          
    backbuffer[y * VGA_WIDTH + x] = color;      
}

//rita en fylld rektangenl pixel for pixel
void vga_draw_rect(int x, int y, int w, int h, uint8_t color)      //funktion som ritar en rektangel i backbuffer
{
    for (int yy = y; yy < y + h; ++yy) {        
        for (int xx = x; xx < x + w; ++xx) {    
            vga_draw_pixel(xx, yy, color);     
        }
    }
}

//ritar en 6x8 siffra eller bokstav, annars block, ritar ett tecken med fonten eller ett block om tecken saknas
void vga_draw_char(int x, int y, char c, uint8_t color)   
{
    const uint8_t *symb = 0;         
    if (c >= '0' && c <= '9') {       
        symb = font_digits[(int)(c - '0')];     
    } else {           
        switch (c) {           
        case 'S': symb = font_letter_S;    break;        
        case 'C': symb = font_letter_C;    break;
        case 'O': symb = font_letter_O2;   break;
        case 'R': symb = font_letter_R2;   break;
        case 'E': symb = font_letter_E2;   break;
        case ':': symb = font_letter_COLON; break; 
        default:
            symb = 0;            
            break;               

        }

    }

    if (!symb) {                
        vga_draw_rect(x, y, 6, 8, color);        
        return;                              

    }

    for (int row = 0; row < 8; ++row) {        
        uint8_t bits = symb[row];              
        for (int col = 0; col < 6; ++col) {    
            if (bits & (1 << (5 - col))) {     
                vga_draw_pixel(x + col, y + row, color);      
                
            }

        }

    }
}

//ritar en textstrang med tecken efter varandra
void vga_draw_string(int x, int y, const char *s, uint8_t color)   //ritar en textstrang med flera tecken efter varandra
{
    while (*s) {     
        vga_draw_char(x, y, *s++, color);        
        x += 8;                            
    }
}

//Author: Soliana Nugusse

const int digit_value[10] = {     //tabell med bitmonster for siffror 0-9 till 7-segments display
    0xC0, 0xF9, 0xA4, 0xB0, 0x99,     
    0x92, 0x82, 0xF8, 0x80, 0x90      

};

void set_display(int display_number, int value)  //funkktion for att skriva ett varde till en viss 7-segment-display
{
    volatile int *display = (volatile int *)(DISPLAY_ADDR + (display_number * 0x10)); 
    *display = value;           

}

void update_score_display(uint32_t score)       //funktion som uppdaterar 7-segments-displayerna med nuvarande score
{
    int sc = (int)score;                
    if (sc > 999) sc = 999;              

    int digit0 = sc % 10;             // ental:sista siffran
    int digit1 = (sc / 10) % 10;      //tiotal
    int digit2 = (sc / 100) %10;      //hundratal

    set_display(0, digit_value[digit0]);     //satterforsta dsiplayen 0 till entalssiffrans segmentmonster
    set_display(1, digit_value[digit1]);
    set_display(2, digit_value[digit2]);
}

/* GAME OVER TEXT */

const uint8_t LETTER_G[8] = {0x0E, 0x11, 0x20, 0x27, 0x21, 0x11, 0x0E, 0x00};
const uint8_t LETTER_A[8] = {0x1E, 0x21, 0x21, 0x3F, 0x21, 0x21, 0x21, 0x00};
const uint8_t LETTER_M[8] = {0x21, 0x33, 0x2D, 0x21, 0x21, 0x21, 0x21, 0x00};
const uint8_t LETTER_E[8] = {0x3F, 0x20, 0x20, 0x3E, 0x20, 0x20, 0x3F, 0x00};
const uint8_t LETTER_O[8] = {0x1E, 0x21, 0x21, 0x21, 0x21, 0x21, 0x1E, 0x00};
const uint8_t LETTER_V[8] = {0x21, 0x21, 0x21, 0x21, 0x12, 0x12, 0x0C, 0x00};
const uint8_t LETTER_R[8] = {0x3E, 0x21, 0x21, 0x3E, 0x28, 0x24, 0x22, 0x00};


void draw_letter6x8(int x, int y, const uint8_t symb[8], uint8_t color)     //ritar en 6x8/bokstaver med given symbol
{
    for (int row = 0; row < 8; ++row) {      
        uint8_t bits = symb[row];            
        for (int col = 0; col < 6; ++col) {   
            if (bits & (1 << (5 - col))) {    
                vga_draw_pixel(x + col, y + row, color);  

            }

        }

    }
}

void draw_game_over_text(void)           
{
    int x = P1_OFFSET_X;                
    int y = 200;                        
    uint8_t col = 12;                   
    draw_letter6x8(x + 0, y, LETTER_G, col);
    draw_letter6x8(x + 8, y, LETTER_A, col);
    draw_letter6x8(x + 16, y, LETTER_M, col);
    draw_letter6x8(x + 24, y, LETTER_E, col);

    x += 8 * 5;                          
    draw_letter6x8(x + 0, y, LETTER_O, col);
    draw_letter6x8(x + 8, y, LETTER_V, col);
    draw_letter6x8(x + 16, y, LETTER_E, col);
    draw_letter6x8(x + 24, y, LETTER_R, col);

}


/* tree */

void draw_tree(int x, int y)           
{
    uint8_t leaf_color = 10;        //krona, fargindex anvands for lockrona
    uint8_t trunk_color = 6;        //stam


    //krona tre nivaer
    vga_draw_rect(x + 2, y, TREE_WIDTH - 4, 4, leaf_color);       //ovre smala delen av kronan
    vga_draw_rect(x + 1, y + 3, TREE_WIDTH - 2, 4, leaf_color);   //mellandelen av kronan
    vga_draw_rect(x, y + 6, TREE_WIDTH, 4, leaf_color);              //nedersta breda delen av kronan



    // stam langst ner
    int trunk_w = 4;         //stammen, 4 pixlar breda
    int trunk_h = 4;         //4 pixlar hog
    int trunk_x = x + (TREE_WIDTH - trunk_w) / 2;            //beraknar x-positionen sa stammen centreras
    int trunk_y = y + TREE_HEIGHT - trunk_h;                //beraknar y-positionen langst ner i tradomradet
    vga_draw_rect(trunk_x, trunk_y, trunk_w, trunk_h, trunk_color);    //ritar stammen som en rektangel

}

void draw_trees(void)
{
    int trees = (int)lines_p1;                 //en rad = ett trad

    if (trees <= 0)                   
        return;                    

    if (trees > MAX_TREES)          //begransa antalet trad sa det blir inga fel an max_trees
        trees = MAX_TREES;           

    const int TREES_PER_COLUMN = 5;              //Max antal trad per column 


    for (int i = 0; i < trees; ++i) {              
        int col = i / TREES_PER_COLUMN;              
        int row = i % TREES_PER_COLUMN;             


        int x = TREE_AREA_X + col * (TREE_WIDTH + 4);                
        int y = TREE_AREA_Y + row * (TREE_HEIGHT + 2);               

        draw_tree(x, y);                                 //ritar ett trad vid den beraknade positionen

    }
}


//Author: Rania Belkaid

/*  U32 ----> str */
void u32_to_str(uint32_t v, char *buf)             //konverterar uint32_T varde till en null-terminerad decimalstrang
{
    char tmp[11];                         
    int i = 0;

    if (v == 0) {        //specialfall: om vardet ar 0
        buf[0] = '0';    //satt forsta tecknet till '0'
        buf[1] = '\0';   //avsluta strangen med null-terminator
        return;        //avsluta funktionen
    }

    while (v > 0 && i < 10) {                //loopar medan det finns siffror kvar och bufferten inte ar full
        tmp[i++] = (char)('0' + (v % 10));    //tar sista siffran (v % 10) och konverterar till tecken
        v /= 10;                             //delar v med 10 for att ga vidare till nasta siffra
    
    }

    int j = 0;              //index for malbuffer
    while (i > 0) {            //loopar  baklanges genom tmp for att vanda ordningen
        buf[j++] = tmp[--i];      //kopierar siffrorna i ratt ordning till buf

    }
    buf[j] = '\0';                //avslutar buf med null-terminator
}


/* ritar tetrisbradet */

void draw_board(void)
{
    for (int r = 0; r < TETRIS_ROWS; ++r) {     
        for (int c = 0; c < TETRIS_COLS; ++c) {      
            uint8_t color = board[r][c];           
            if (color) {                  
                vga_draw_rect(P1_OFFSET_X + c * CELL_SIZE,      
                             BOARD_OFFSET_Y + r * CELL_SIZE,       
                             CELL_SIZE - 1,                     
                             CELL_SIZE - 1,                      
                             color);                   

            }

        }

    }


    /* rita aktiva block */

    if (!game_over) {
        const tetromino_def_t *t = &tetrominos[cur_shape];            
        const piece_rot_t *r = &t->rot[cur_rot];                 
        for (int i = 0; i < 4; ++i) {                                   
            int x = cur_x + r->x[i];                        
            int y = cur_y + r->y[i];                        
            if (y >= 0 && y < TETRIS_ROWS &&          
                x >= 0 && x < TETRIS_COLS) {             
                vga_draw_rect(P1_OFFSET_X + x * CELL_SIZE,       
                             BOARD_OFFSET_Y + y * CELL_SIZE,
                             CELL_SIZE - 1,
                             CELL_SIZE -1,
                             t->color);

            }

        }
    }
}


/* ritar hela tetris skarmen */

void tetris_render(void)
{
    vga_clear(0);

    // ram runt spelomradet
    vga_draw_rect(P1_OFFSET_X - 2, BOARD_OFFSET_Y - 2,
                 TETRIS_COLS * CELL_SIZE + 4, 2, 1);   //TOPP
    vga_draw_rect(P1_OFFSET_X - 2, BOARD_OFFSET_Y + TETRIS_ROWS * CELL_SIZE + 2,
                 TETRIS_COLS * CELL_SIZE + 4, 2, 1); //BOTTEN
    vga_draw_rect(P1_OFFSET_X - 2, BOARD_OFFSET_Y - 2, 2, TETRIS_ROWS * CELL_SIZE + 4, 1);   //VANSTER
    vga_draw_rect(P1_OFFSET_X + TETRIS_COLS * CELL_SIZE + 2, BOARD_OFFSET_Y - 2, 2, TETRIS_ROWS * CELL_SIZE + 4, 1);    //HOGER

    draw_board();             //ritar alla block och den aktiva biten pa spelbradet


    /* score-ruta till hoger */

    vga_draw_rect(SCORE_OFFSET_X - 2, SCORE_OFFSET_Y - 2, 80, 40, 1);       //RITAR BAKGRUNDSREKTANGEL FOR SCORE OMRADET
    vga_draw_string(SCORE_OFFSET_X, SCORE_OFFSET_Y, " SCORE:", 15);     //RITAR SCORE STRANGEN
    

    char buf[12];
    u32_to_str(score_p1, buf);
    vga_draw_string(SCORE_OFFSET_X, SCORE_OFFSET_Y + 10, buf, 15);
    
    // rita traden under score
    draw_trees();         //anropar funktionen som ritar traden

    if (game_over) {
        draw_game_over_text();
    }
    /* kopierar backbuffer, vga*/
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; ++i) {       //loopar genom all pixlar
        VGA[i] = backbuffer[i];               //skriver varje pixel fran backbuffer till verkliga vga-minnet
    }

}
