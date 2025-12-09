/* this file defines the InputStaet structure abd declares two functions, so the game can read the switch inputs*/

//Author: Soliana Nugusse

#ifndef INPUT_H
#define INPUT_H

typedef struct {   
    int left;  //ett heltal som visar vansterkanppen, aktiv 1 sw0
    int right; //sw1
    int rotate; //sw2
    int down; //sw3
    int reset; //sw9 
} InputState; 

void input_init(void);  //funktiondeklaration, implementeras i input.c
InputState input_get_state(void); 

#endif  