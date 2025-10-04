#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "TextureManager.h"
#include <string>

class Game {
public:
    Game();
    void run();

private:
    Board board;
    PieceColor currentTurn;
    Vector2 selectedPos;
    bool isCheckmate;
    std::string winner;

    void handleInput();
    void draw();
    void update();
    bool isKingInCheck(PieceColor kingColor);
    bool isMoveValidWithCheck(int fromRow, int fromCol, int toRow, int toCol);
    bool isCheckmateCondition(PieceColor kingColor);
    void adjustWindowSize();
};

#endif // GAME_H
