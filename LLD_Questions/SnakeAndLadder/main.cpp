#include <iostream>
#include <vector>

#include "SnakeAndLadder.cpp"

int main () 
{
    int boardSize=10;
    std::vector<std::vector<int>> snakes{{61,4},{28,6},{97,32},{89,50}};
    std::vector<std::vector<int>> ladders{{9,30},{15,58},{21,42},{49,71},{55,87},{64,99},{69,94}};
    int players = 3;
    int dices = 1;
    SnakeAndLadder game = SnakeAndLadder(boardSize,snakes,ladders,players,dices);
   
    game.play();
    return 0;
    
    
} 
