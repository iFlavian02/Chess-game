#ifndef BOARD_H
#define BOARD_H

#include "Piece.h"
#include <vector>

class Board {
public:
    Board();
    void initialize();
    void draw(int squareSize);
    Piece getPiece(int row, int col) const;
    void movePiece(int fromRow, int fromCol, int toRow, int toCol);
    bool isPathClear(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isMoveValid(int fromRow, int fromCol, int toRow, int toCol) const;

private:
    Piece grid[8][8];
};

#endif // BOARD_H
