#pragma once
#include "../core/PluginSystem.hpp"
#include "../core/Vec2.hpp"
#include "../core/GameState.hpp"
#include "../algorithms/AStar.hpp"
#include <vector>

enum class GhostMode {
    CHASE,
    SCATTER,
    FRIGHTENED,
    EATEN
};

class GhostAIPlugin : public DebugPlugin {
public:
    void update(const GameState& gameState) override;
    void render(int x, int y, int width, int height) override;
    std::string getName() const override { return "Ghost AI Debugger"; }

private:
    struct GhostDebugInfo {
        Vec2 position;
        Vec2 target;
        GhostMode mode;
        std::vector<Vec2> path;
        float distanceToPacman;
        Direction currentDirection;
        Direction plannedDirection;
    };

    std::vector<GhostDebugInfo> ghostInfo;
    std::vector<AStarResult> pathResults;

    void analyzeGhost(int ghostIndex, const GameState& gameState);
    Vec2 getGhostTarget(int ghostIndex, const GameState& gameState, GhostMode mode);
    GhostMode determineGhostMode(int ghostIndex, const GameState& gameState);
    std::string modeToString(GhostMode mode);
};