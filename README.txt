ECOTETRIS IN C (DTEKV)

Ecotetris is a simplified Tetris game implemented for the DTEKV-board. 
The project was developed as part of the IS1500 course. 

GAME DESCRIPTION 

Our game is a regular Tetris game, but with a little twist. Every time you delete a row you plant a tree. 

for each block thats falls you get 10 points

for every deleted row you get 100 points and you get to plant a tree. The number of cleared lines is visualized as tress in the side panel. 

When the board reaches the top, the game ends and "GAME OVER" is displayed. 

The game can be reset with SW9


HOW TO PLAY

SW0 = move left
SW1 = move right
SW2 = rotate block
SW3 = drop fatser
SW9 = reset game

HOW TO RUN
compile the project with the DTEK-V RISC-V tools
Upload the compiled file to the DTEK-V board
Run the program using the DTEK-V execution tools
Make clean
Make
jtagd --user-start
dtekv-run main.bin



Authors: Solian Nugusse & Rania Belkaid

