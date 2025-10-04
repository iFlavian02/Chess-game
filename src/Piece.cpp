#include "Piece.h"
#include <string>

Piece::Piece(PieceType type, PieceColor color) : type(type), color(color) {}

PieceType Piece::getType() const {
    return type;
}

PieceColor Piece::getColor() const {
    return color;
}

Texture2D Piece::getTexture() const {
    return TextureManager::getTexture(type, color);
}

void Piece::setType(PieceType type) {
    this->type = type;
}

void Piece::setColor(PieceColor color) {
    this->color = color;
}
