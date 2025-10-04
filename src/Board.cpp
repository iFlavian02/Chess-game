#include "Board.h"
#include <cmath>

Board::Board() {
    initialize();
}

void Board::initialize() {
    for (int i = 0; i < 8; i++) {
        grid[1][i] = Piece(PieceType::Pawn, PieceColor::Black);
        grid[6][i] = Piece(PieceType::Pawn, PieceColor::White);
    }

    PieceColor colors[] = {PieceColor::Black, PieceColor::White};
    int rows[] = {0, 7};

    for (int i = 0; i < 2; i++) {
        grid[rows[i]][0] = Piece(PieceType::Rook, colors[i]);
        grid[rows[i]][7] = Piece(PieceType::Rook, colors[i]);
        grid[rows[i]][1] = Piece(PieceType::Knight, colors[i]);
        grid[rows[i]][6] = Piece(PieceType::Knight, colors[i]);
        grid[rows[i]][2] = Piece(PieceType::Bishop, colors[i]);
        grid[rows[i]][5] = Piece(PieceType::Bishop, colors[i]);
        grid[rows[i]][3] = Piece(PieceType::Queen, colors[i]);
        grid[rows[i]][4] = Piece(PieceType::King, colors[i]);
    }
}

void Board::draw(int squareSize) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Color squareColor = ((row + col) % 2 == 0) ? LIGHTGRAY : DARKGRAY;
            DrawRectangle(col * squareSize, row * squareSize, squareSize, squareSize, squareColor);

            Piece p = grid[row][col];
            if (p.getType() != PieceType::None) {
                Texture2D texture = p.getTexture();
                DrawTexturePro(
                    texture, 
                    (Rectangle){0, 0, (float)texture.width, (float)texture.height}, 
                    (Rectangle){(float)(col * squareSize), (float)(row * squareSize), (float)squareSize, (float)squareSize}, 
                    (Vector2){0, 0}, 
                    0.0f, 
                    WHITE
                );
            }
        }
    }
}

Piece Board::getPiece(int row, int col) const {
    return grid[row][col];
}

void Board::movePiece(int fromRow, int fromCol, int toRow, int toCol) {
    grid[toRow][toCol] = grid[fromRow][fromCol];
    grid[fromRow][fromCol] = Piece();
}

bool Board::isPathClear(int fromRow, int fromCol, int toRow, int toCol) const {
    int rowStep = (toRow > fromRow) ? 1 : ((toRow < fromRow) ? -1 : 0);
    int colStep = (toCol > fromCol) ? 1 : ((toCol < fromCol) ? -1 : 0);

    int currentRow = fromRow + rowStep;
    int currentCol = fromCol + colStep;

    while (currentRow != toRow || currentCol != toCol) {
        if (grid[currentRow][currentCol].getType() != PieceType::None) {
            return false;
        }
        currentRow += rowStep;
        currentCol += colStep;
    }

    return true;
}

bool Board::isMoveValid(int fromRow, int fromCol, int toRow, int toCol) const {
    Piece fromPiece = getPiece(fromRow, fromCol);
    Piece toPiece = getPiece(toRow, toCol);

    if (fromPiece.getType() == PieceType::None || fromPiece.getColor() == toPiece.getColor()) {
        return false;
    }

    switch (fromPiece.getType()) {
        case PieceType::Pawn: {
            int direction = (fromPiece.getColor() == PieceColor::White) ? -1 : 1;
            // Standard move
            if (toCol == fromCol && toPiece.getType() == PieceType::None) {
                if (toRow == fromRow + direction) return true;
                // Initial double move
                if (((fromRow == 6 && fromPiece.getColor() == PieceColor::White) || (fromRow == 1 && fromPiece.getColor() == PieceColor::Black)) && toRow == fromRow + 2 * direction && isPathClear(fromRow, fromCol, toRow, toCol)) {
                    return true;
                }
            }
            // Capture
            if (abs(toCol - fromCol) == 1 && toRow == fromRow + direction && toPiece.getType() != PieceType::None) {
                return true;
            }
            break;
        }
        case PieceType::Rook:
            return (fromRow == toRow || fromCol == toCol) && isPathClear(fromRow, fromCol, toRow, toCol);
        case PieceType::Knight:
            return (abs(fromRow - toRow) == 2 && abs(fromCol - toCol) == 1) || (abs(fromRow - toRow) == 1 && abs(fromCol - toCol) == 2);
        case PieceType::Bishop:
            return abs(fromRow - toRow) == abs(fromCol - toCol) && isPathClear(fromRow, fromCol, toRow, toCol);
        case PieceType::Queen:
            return (fromRow == toRow || fromCol == toCol || abs(fromRow - toRow) == abs(fromCol - toCol)) && isPathClear(fromRow, fromCol, toRow, toCol);
        case PieceType::King:
            return abs(fromRow - toRow) <= 1 && abs(fromCol - toCol) <= 1;
        default:
            return false;
    }
    return false;
}
