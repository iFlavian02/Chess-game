#ifndef PIECE_H
#define PIECE_H

#include "raylib.h"
#include "TextureManager.h"

enum class PieceType { None, Pawn, Rook, Knight, Bishop, Queen, King };
enum class PieceColor { White, Black, None };

class Piece {
public:
    Piece(PieceType type = PieceType::None, PieceColor color = PieceColor::None);

    PieceType getType() const;
    PieceColor getColor() const;
    Texture2D getTexture() const;

    void setType(PieceType type);
    void setColor(PieceColor color);

private:
    PieceType type;
    PieceColor color;
};

#endif // PIECE_H
