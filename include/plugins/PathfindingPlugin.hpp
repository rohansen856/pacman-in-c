#pragma once
#include "../core/PluginSystem.hpp"
#include "../algorithms/AStar.hpp"
#include <vector>

class PathfindingPlugin : public DebugPlugin {
public:
    void update(const GameState& gameState) override;
    void render(int x, int y, int width, int height) override;
    std::string getName() const override { return "Pathfinding Visualizer"; }

private:
    AStarResult lastResult;
    Vec2 currentTarget;
    bool hasValidPath = false;
    std::vector<Vec2> foodPositions;

    void findNearestFood(const GameState& gameState);
};