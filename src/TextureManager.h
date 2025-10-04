#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include "raylib.h"
#include <map>

enum class PieceType;
enum class PieceColor;

class TextureManager {
public:
    static void loadTextures();
    static void unloadTextures();
    static Texture2D getTexture(PieceType type, PieceColor color);

private:
    static std::map<PieceType, Texture2D> whiteTextures;
    static std::map<PieceType, Texture2D> blackTextures;
};

#endif // TEXTURE_MANAGER_H