#include "Game.h"
#include <iostream>
#include <algorithm>

Game::Game() : currentTurn(PieceColor::White), selectedPos({-1, -1}), isCheckmate(false), winner("") {}

void Game::run() {
    int monitorHeight = GetMonitorHeight(GetCurrentMonitor());
    if (monitorHeight <= 0) {
        monitorHeight = 1000; // Default 1000 if we can't get monitor height
    }
    int windowSize = (monitorHeight * 2) / 3;
    windowSize = (windowSize / 8) * 8;

    InitWindow(windowSize, windowSize, "Chess Game");
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetTargetFPS(60);

    TextureManager::loadTextures();
    board.initialize();

    while (!WindowShouldClose()) {
        update();
        draw();
    }

    TextureManager::unloadTextures();
    CloseWindow();
}

void Game::update() {
    adjustWindowSize();
    handleInput();
}

void Game::handleInput() {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !isCheckmate) {
        int squareSize = GetScreenWidth() / 8;
        Vector2 mousePos = GetMousePosition();
        int col = mousePos.x / squareSize;
        int row = mousePos.y / squareSize;

        if (selectedPos.x == -1) {
            if (board.getPiece(row, col).getColor() == currentTurn) {
                selectedPos = {(float)row, (float)col};
            }
        } else {
            if (isMoveValidWithCheck((int)selectedPos.x, (int)selectedPos.y, row, col)) {
                board.movePiece((int)selectedPos.x, (int)selectedPos.y, row, col);
                currentTurn = (currentTurn == PieceColor::White) ? PieceColor::Black : PieceColor::White;
                if (isCheckmateCondition(currentTurn)) {
                    isCheckmate = true;
                    winner = (currentTurn == PieceColor::White) ? "Black" : "White";
                }
            }
            selectedPos = {-1, -1};
        }
    }
}

void Game::draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    board.draw(GetScreenWidth() / 8);

    if (isCheckmate) {
        int windowSize = GetScreenWidth();
        DrawText("Checkmate!", windowSize / 2 - MeasureText("Checkmate!", 40) / 2, windowSize / 2 - 40, 40, RED);
        std::string winnerText = winner + " wins!";
        DrawText(winnerText.c_str(), windowSize / 2 - MeasureText(winnerText.c_str(), 40) / 2, windowSize / 2, 40, RED);
    }

    EndDrawing();
}

bool Game::isKingInCheck(PieceColor kingColor) {
    int kingRow = -1, kingCol = -1;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Piece p = board.getPiece(row, col);
            if (p.getType() == PieceType::King && p.getColor() == kingColor) {
                kingRow = row;
                kingCol = col;
                break;
            }
        }
    }

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Piece p = board.getPiece(row, col);
            if (p.getColor() != kingColor && p.getColor() != PieceColor::None) {
                if (board.isMoveValid(row, col, kingRow, kingCol)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool Game::isMoveValidWithCheck(int fromRow, int fromCol, int toRow, int toCol) {
    if (!board.isMoveValid(fromRow, fromCol, toRow, toCol)) {
        return false;
    }

    Board tempBoard = board;
    tempBoard.movePiece(fromRow, fromCol, toRow, toCol);

    PieceColor movingColor = tempBoard.getPiece(toRow, toCol).getColor();
    
    // Temporarily switch to the other player's perspective to check for a check
    int kingRow = -1, kingCol = -1;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Piece p = tempBoard.getPiece(row, col);
            if (p.getType() == PieceType::King && p.getColor() == movingColor) {
                kingRow = row;
                kingCol = col;
                break;
            }
        }
    }

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Piece p = tempBoard.getPiece(row, col);
            if (p.getColor() != movingColor && p.getColor() != PieceColor::None) {
                if (tempBoard.isMoveValid(row, col, kingRow, kingCol)) {
                    return false; // The move is invalid if it leaves the king in check
                }
            }
        }
    }

    return true;
}

bool Game::isCheckmateCondition(PieceColor kingColor) {
    if (!isKingInCheck(kingColor)) {
        return false;
    }

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            if (board.getPiece(row, col).getColor() == kingColor) {
                for (int toRow = 0; toRow < 8; ++toRow) {
                    for (int toCol = 0; toCol < 8; ++toCol) {
                        if (isMoveValidWithCheck(row, col, toRow, toCol)) {
                            return false; // Found a valid move
                        }
                    }
                }
            }
        }
    }

    return true;
}

void Game::adjustWindowSize() {
    int windowWidth = GetScreenWidth();
    int windowHeight = GetScreenHeight();
    
    int newSize = std::min(windowWidth, windowHeight);
    newSize = (newSize / 8) * 8;
    SetWindowSize(newSize, newSize);
}
