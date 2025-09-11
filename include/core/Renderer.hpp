#pragma once
#include "GameState.hpp"
#include <ncurses.h>

class Renderer {
public:
    Renderer();
    ~Renderer();

    bool initialize();
    void cleanup();

    void clear();
    void render(const GameState& gameState);
    void renderMap(const GameMap& map);
    void renderEntities(const GameState& gameState);
    void renderDebugOverlay(const GameState& gameState);
    void present();

    void drawPathfindingVisualization(const std::vector<Vec2>& path,
                                    const std::vector<Vec2>& openSet,
                                    const std::vector<Vec2>& closedSet);

    int getKey();

private:
    bool initialized;
    int screenWidth, screenHeight;
    int gameAreaWidth, gameAreaHeight;
    int debugAreaX, debugAreaY;

    void initializeColors();
    char getCellChar(CellType type) const;
    int getCellColor(CellType type) const;
};

enum Colors {
    COLOR_WALL = 1,
    COLOR_DOT,
    COLOR_POWER_PELLET,
    COLOR_PACMAN,
    COLOR_GHOST,
    COLOR_GHOST_FRIGHTENED,
    COLOR_PATH,
    COLOR_OPEN_NODE,
    COLOR_CLOSED_NODE,
    COLOR_DEBUG_TEXT
};