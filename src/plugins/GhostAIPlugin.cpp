#include "../../include/plugins/GhostAIPlugin.hpp"
#include "../../include/core/GameState.hpp"
#include <ncurses.h>
#include <algorithm>

void GhostAIPlugin::update(const GameState& gameState) {
    ghostInfo.clear();
    pathResults.clear();

    for (size_t i = 0; i < gameState.ghostPositions.size(); i++) {
        analyzeGhost(i, gameState);
    }
}

void GhostAIPlugin::analyzeGhost(int ghostIndex, const GameState& gameState) {
    if (ghostIndex >= gameState.ghostPositions.size()) return;

    GhostDebugInfo info;
    info.position = gameState.ghostPositions[ghostIndex];
    info.currentDirection = ghostIndex < gameState.ghostDirections.size() ?
                           gameState.ghostDirections[ghostIndex] : Direction::NONE;
    info.distanceToPacman = info.position.manhattanDistance(gameState.pacmanPos);

    info.mode = determineGhostMode(ghostIndex, gameState);
    info.target = getGhostTarget(ghostIndex, gameState, info.mode);

    if (gameState.map && info.target != Vec2(-1, -1)) {
        AStarResult result = AStar::findPath(*gameState.map, info.position, info.target);
        pathResults.push_back(result);

        if (result.found && !result.path.empty()) {
            info.path = result.path;
            if (result.path.size() > 1) {
                Vec2 nextPos = result.path[1];
                Vec2 direction = nextPos - info.position;

                if (direction == Vec2(0, -1)) info.plannedDirection = Direction::UP;
                else if (direction == Vec2(0, 1)) info.plannedDirection = Direction::DOWN;
                else if (direction == Vec2(-1, 0)) info.plannedDirection = Direction::LEFT;
                else if (direction == Vec2(1, 0)) info.plannedDirection = Direction::RIGHT;
                else info.plannedDirection = Direction::NONE;
            }
        }
    }

    ghostInfo.push_back(info);
}

GhostMode GhostAIPlugin::determineGhostMode(int ghostIndex, const GameState& gameState) {
    if (gameState.powerMode) {
        return GhostMode::FRIGHTENED;
    }

    if (ghostInfo.size() > ghostIndex) {
        float distance = gameState.ghostPositions[ghostIndex].manhattanDistance(gameState.pacmanPos);
        if (distance < 8.0f) {
            return GhostMode::CHASE;
        }
    }

    return GhostMode::SCATTER;
}

Vec2 GhostAIPlugin::getGhostTarget(int ghostIndex, const GameState& gameState, GhostMode mode) {
    switch (mode) {
        case GhostMode::CHASE:
            return gameState.pacmanPos;

        case GhostMode::FRIGHTENED:
            if (gameState.map) {
                return gameState.map->getGhostSpawn();
            }
            break;

        case GhostMode::SCATTER:
            if (gameState.map) {
                int corners[][2] = {{0, 0}, {gameState.map->getWidth()-1, 0},
                                  {0, gameState.map->getHeight()-1},
                                  {gameState.map->getWidth()-1, gameState.map->getHeight()-1}};
                if (ghostIndex < 4) {
                    return Vec2(corners[ghostIndex][0], corners[ghostIndex][1]);
                }
            }
            break;

        case GhostMode::EATEN:
            if (gameState.map) {
                return gameState.map->getGhostSpawn();
            }
            break;
    }

    return Vec2(-1, -1);
}

std::string GhostAIPlugin::modeToString(GhostMode mode) {
    switch (mode) {
        case GhostMode::CHASE: return "CHASE";
        case GhostMode::SCATTER: return "SCATTER";
        case GhostMode::FRIGHTENED: return "FRIGHTENED";
        case GhostMode::EATEN: return "EATEN";
        default: return "UNKNOWN";
    }
}

void GhostAIPlugin::render(int x, int y, int width, int height) {
    mvprintw(y, x, "=== GHOST AI DEBUG ===");

    for (size_t i = 0; i < ghostInfo.size() && i < 4; i++) {
        const auto& ghost = ghostInfo[i];
        int lineY = y + 1 + i * 3;

        mvprintw(lineY, x, "Ghost %zu: Pos(%d,%d) Mode:%s",
                i + 1, ghost.position.x, ghost.position.y,
                modeToString(ghost.mode).c_str());

        mvprintw(lineY + 1, x + 2, "Target:(%d,%d) Dist:%.1f",
                ghost.target.x, ghost.target.y, ghost.distanceToPacman);

        mvprintw(lineY + 2, x + 2, "Path Length:%zu Next Dir:%s",
                ghost.path.size(),
                ghost.plannedDirection == Direction::UP ? "UP" :
                ghost.plannedDirection == Direction::DOWN ? "DOWN" :
                ghost.plannedDirection == Direction::LEFT ? "LEFT" :
                ghost.plannedDirection == Direction::RIGHT ? "RIGHT" : "NONE");
    }
}