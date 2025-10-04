#include "TextureManager.h"
#include "Piece.h"
#include <string>

std::map<PieceType, Texture2D> TextureManager::whiteTextures;
std::map<PieceType, Texture2D> TextureManager::blackTextures;

void TextureManager::loadTextures() {
    const char* types[] = {"Pawn", "Rook", "Knight", "Bishop", "Queen", "King"};
    PieceType pieceTypes[] = {PieceType::Pawn, PieceType::Rook, PieceType::Knight, PieceType::Bishop, PieceType::Queen, PieceType::King};

    for (int i = 0; i < 6; i++) {
        std::string whitePath = "resources/textures/w" + std::string(types[i]) + ".png";
        whiteTextures[pieceTypes[i]] = LoadTexture(whitePath.c_str());

        std::string blackPath = "resources/textures/b" + std::string(types[i]) + ".png";
        blackTextures[pieceTypes[i]] = LoadTexture(blackPath.c_str());
    }
}

void TextureManager::unloadTextures() {
    for (auto const& [key, val] : whiteTextures) {
        UnloadTexture(val);
    }
    for (auto const& [key, val] : blackTextures) {
        UnloadTexture(val);
    }
}

Texture2D TextureManager::getTexture(PieceType type, PieceColor color) {
    if (color == PieceColor::White) {
        return whiteTextures[type];
    } else {
        return blackTextures[type];
    }
}
