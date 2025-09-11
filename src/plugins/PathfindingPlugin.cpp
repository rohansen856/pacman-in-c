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
    attron(A_BOLD);
    mvprintw(y, x, "[A* PATHFINDING]");
    attroff(A_BOLD);

    mvprintw(y + 1, x, "Target: (%d,%d)", currentTarget.x, currentTarget.y);
    mvprintw(y + 2, x, "Status: %s", hasValidPath ? "PATH FOUND" : "NO PATH");

    if (hasValidPath && lastResult.found) {
        mvprintw(y + 3, x, "Length: %zu steps", lastResult.path.size());
        mvprintw(y + 4, x, "Explored: %d nodes", lastResult.nodesExplored);

        if (lastResult.path.size() > 1) {
            mvprintw(y + 5, x, "Next: (%d,%d)", lastResult.path[1].x, lastResult.path[1].y);
        }
    }

    mvprintw(y + 6, x, "Food left: %zu", foodPositions.size());
}