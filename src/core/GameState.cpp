#include "../../include/core/GameState.hpp"
#include <cmath>

GameMap::GameMap(int width, int height) : width(width), height(height) {
    cells.resize(height, std::vector<CellType>(width, CellType::EMPTY));
}

void GameMap::loadMap(const std::vector<std::string>& mapData) {
    for (int y = 0; y < height && y < mapData.size(); y++) {
        for (int x = 0; x < width && x < mapData[y].length(); x++) {
            char c = mapData[y][x];
            switch (c) {
                case '#': cells[y][x] = CellType::WALL; break;
                case '.': cells[y][x] = CellType::DOT; break;
                case 'o': cells[y][x] = CellType::POWER_PELLET; break;
                case 'G': cells[y][x] = CellType::GHOST_SPAWN; break;
                default: cells[y][x] = CellType::EMPTY; break;
            }
        }
    }
}

CellType GameMap::getCell(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        return CellType::WALL;
    }
    return cells[y][x];
}

CellType GameMap::getCell(const Vec2& pos) const {
    return getCell(pos.x, pos.y);
}

void GameMap::setCell(int x, int y, CellType type) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        cells[y][x] = type;
    }
}

bool GameMap::isWall(int x, int y) const {
    return getCell(x, y) == CellType::WALL;
}

bool GameMap::isWall(const Vec2& pos) const {
    return isWall(pos.x, pos.y);
}

bool GameMap::isValidPosition(const Vec2& pos) const {
    return pos.x >= 0 && pos.x < width && pos.y >= 0 && pos.y < height && !isWall(pos);
}

std::vector<Vec2> GameMap::getNeighbors(const Vec2& pos) const {
    std::vector<Vec2> neighbors;
    Vec2 directions[] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

    for (const Vec2& dir : directions) {
        Vec2 newPos = pos + dir;
        if (isValidPosition(newPos)) {
            neighbors.push_back(newPos);
        }
    }
    return neighbors;
}

std::vector<Vec2> GameMap::getDots() const {
    std::vector<Vec2> dots;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (cells[y][x] == CellType::DOT) {
                dots.push_back(Vec2(x, y));
            }
        }
    }
    return dots;
}

std::vector<Vec2> GameMap::getPowerPellets() const {
    std::vector<Vec2> pellets;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (cells[y][x] == CellType::POWER_PELLET) {
                pellets.push_back(Vec2(x, y));
            }
        }
    }
    return pellets;
}

Vec2 GameMap::getGhostSpawn() const {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (cells[y][x] == CellType::GHOST_SPAWN) {
                return Vec2(x, y);
            }
        }
    }
    return Vec2(width / 2, height / 2);
}

GameState::GameState() : score(0), lives(3), gameOver(false), powerMode(false), powerModeTimer(0) {
    pacmanPos = Vec2(1, 1);
    pacmanDir = Direction::NONE;

    ghostPositions = {
        Vec2(10, 10), Vec2(11, 10), Vec2(12, 10), Vec2(13, 10)
    };
    ghostDirections = {Direction::UP, Direction::DOWN, Direction::LEFT, Direction::RIGHT};
}

Vec2 GameState::getDirectionVector(Direction dir) const {
    switch (dir) {
        case Direction::UP: return Vec2(0, -1);
        case Direction::DOWN: return Vec2(0, 1);
        case Direction::LEFT: return Vec2(-1, 0);
        case Direction::RIGHT: return Vec2(1, 0);
        default: return Vec2(0, 0);
    }
}

bool GameState::canMove(const Vec2& pos, Direction dir) const {
    Vec2 newPos = pos + getDirectionVector(dir);
    return map && map->isValidPosition(newPos);
}

void GameState::movePacman(Direction dir) {
    if (canMove(pacmanPos, dir)) {
        pacmanPos = pacmanPos + getDirectionVector(dir);
        pacmanDir = dir;

        if (map) {
            CellType cell = map->getCell(pacmanPos);
            if (cell == CellType::DOT) {
                map->setCell(pacmanPos.x, pacmanPos.y, CellType::EMPTY);
                score += 10;
            } else if (cell == CellType::POWER_PELLET) {
                map->setCell(pacmanPos.x, pacmanPos.y, CellType::EMPTY);
                score += 50;
                powerMode = true;
                powerModeTimer = 200;
            }
        }
    }
}

void GameState::updateGhosts() {
    // Simple ghost AI - will be enhanced with A* pathfinding
    for (size_t i = 0; i < ghostPositions.size(); i++) {
        Vec2& ghost = ghostPositions[i];
        Direction& ghostDir = ghostDirections[i];

        if (!canMove(ghost, ghostDir)) {
            Direction newDirs[] = {Direction::UP, Direction::DOWN, Direction::LEFT, Direction::RIGHT};
            for (Direction newDir : newDirs) {
                if (canMove(ghost, newDir)) {
                    ghostDir = newDir;
                    break;
                }
            }
        }

        if (canMove(ghost, ghostDir)) {
            ghost = ghost + getDirectionVector(ghostDir);
        }
    }
}

void GameState::update() {
    if (gameOver) return;

    updateGhosts();

    if (powerMode) {
        powerModeTimer--;
        if (powerModeTimer <= 0) {
            powerMode = false;
        }
    }

    for (const Vec2& ghost : ghostPositions) {
        if (ghost == pacmanPos) {
            if (powerMode) {
                score += 200;
            } else {
                lives--;
                if (lives <= 0) {
                    gameOver = true;
                }
            }
        }
    }
}