#pragma once
#include "Vec2.hpp"
#include <vector>
#include <memory>
#include <string>

enum class CellType {
    EMPTY,
    WALL,
    DOT,
    POWER_PELLET,
    GHOST_SPAWN
};

enum class Direction {
    UP, DOWN, LEFT, RIGHT, NONE
};

class GameMap {
public:
    GameMap(int width, int height);
    void loadMap(const std::vector<std::string>& mapData);

    CellType getCell(int x, int y) const;
    CellType getCell(const Vec2& pos) const;
    void setCell(int x, int y, CellType type);

    bool isWall(int x, int y) const;
    bool isWall(const Vec2& pos) const;
    bool isValidPosition(const Vec2& pos) const;

    std::vector<Vec2> getNeighbors(const Vec2& pos) const;

    int getWidth() const { return width; }
    int getHeight() const { return height; }

    std::vector<Vec2> getDots() const;
    std::vector<Vec2> getPowerPellets() const;
    Vec2 getGhostSpawn() const;

private:
    int width, height;
    std::vector<std::vector<CellType>> cells;
};

class GameState {
public:
    GameState();

    Vec2 pacmanPos;
    Direction pacmanDir;
    std::vector<Vec2> ghostPositions;
    std::vector<Direction> ghostDirections;

    int score;
    int lives;
    bool gameOver;
    bool powerMode;
    int powerModeTimer;

    std::unique_ptr<GameMap> map;

    void update();
    void movePacman(Direction dir);
    void updateGhosts();

    bool canMove(const Vec2& pos, Direction dir) const;
    Vec2 getDirectionVector(Direction dir) const;
};