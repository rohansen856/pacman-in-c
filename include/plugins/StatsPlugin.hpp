#pragma once
#include "../core/PluginSystem.hpp"
#include "../core/Vec2.hpp"
#include <chrono>

class StatsPlugin : public DebugPlugin {
public:
    void update(const GameState& gameState) override;
    void render(int x, int y, int width, int height) override;
    std::string getName() const override { return "Game Statistics"; }

private:
    struct Stats {
        Vec2 pacmanPos;
        int score;
        int lives;
        bool powerMode;
        int powerModeTimer;
        std::vector<Vec2> ghostPositions;
        float fps;
        int frameCount;
        std::chrono::steady_clock::time_point lastFpsUpdate;
    } stats;

    void updateFPS();
};