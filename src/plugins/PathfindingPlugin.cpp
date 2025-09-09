#include "../../include/plugins/PathfindingPlugin.hpp"
#include "../../include/core/GameState.hpp"
#include <ncurses.h>
#include <algorithm>
#include <climits>

void PathfindingPlugin::update(const GameState& gameState) {
    if (!gameState.map) return;

    findNearestFood(gameState);

    if (hasValidPath && currentTarget != Vec2(-1, -1)) {
        lastResult = AStar::findPath(*gameState.map, gameState.pacmanPos, currentTarget, gameState.ghostPositions);
        hasValidPath = lastResult.found;
    }
}

void PathfindingPlugin::findNearestFood(const GameState& gameState) {
    foodPositions = gameState.map->getDots();
    auto powerPellets = gameState.map->getPowerPellets();
    foodPositions.insert(foodPositions.end(), powerPellets.begin(), powerPellets.end());

    if (foodPositions.empty()) {
        hasValidPath = false;
        return;
    }

    Vec2 nearest = foodPositions[0];
    int minDistance = INT_MAX;

    for (const Vec2& food : foodPositions) {
        int distance = gameState.pacmanPos.manhattanDistance(food);
        if (distance < minDistance) {
            minDistance = distance;
            nearest = food;
        }
    }

    currentTarget = nearest;
    hasValidPath = true;
}

void PathfindingPlugin::render(int x, int y, int width, int height) {
    mvprintw(y, x, "=== PATHFINDING DEBUG ===");
    mvprintw(y + 1, x, "Target: (%d, %d)", currentTarget.x, currentTarget.y);
    mvprintw(y + 2, x, "Path Found: %s", hasValidPath ? "YES" : "NO");

    if (hasValidPath) {
        mvprintw(y + 3, x, "Path Length: %zu", lastResult.path.size());
        mvprintw(y + 4, x, "Nodes Explored: %d", lastResult.nodesExplored);

        if (!lastResult.path.empty()) {
            mvprintw(y + 5, x, "Next Move: (%d, %d)",
                    lastResult.path.size() > 1 ? lastResult.path[1].x : currentTarget.x,
                    lastResult.path.size() > 1 ? lastResult.path[1].y : currentTarget.y);
        }

        mvprintw(y + 6, x, "Open Nodes: %zu", lastResult.openSet.size());
        mvprintw(y + 7, x, "Closed Nodes: %zu", lastResult.closedSet.size());
    }

    mvprintw(y + 8, x, "Food Remaining: %zu", foodPositions.size());
}