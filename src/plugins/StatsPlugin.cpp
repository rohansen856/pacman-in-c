#include "../../include/plugins/StatsPlugin.hpp"
#include "../../include/core/GameState.hpp"
#include <ncurses.h>

void StatsPlugin::update(const GameState& gameState) {
    stats.pacmanPos = gameState.pacmanPos;
    stats.score = gameState.score;
    stats.lives = gameState.lives;
    stats.powerMode = gameState.powerMode;
    stats.powerModeTimer = gameState.powerModeTimer;
    stats.ghostPositions = gameState.ghostPositions;

    updateFPS();
}

void StatsPlugin::updateFPS() {
    stats.frameCount++;
    auto now = std::chrono::steady_clock::now();

    if (stats.frameCount == 1) {
        stats.lastFpsUpdate = now;
    }

    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(now - stats.lastFpsUpdate);
    if (duration.count() >= 1000) {
        stats.fps = stats.frameCount * 1000.0f / duration.count();
        stats.frameCount = 0;
        stats.lastFpsUpdate = now;
    }
}

void StatsPlugin::render(int x, int y, int width, int height) {
    mvprintw(y, x, "=== GAME STATISTICS ===");
    mvprintw(y + 1, x, "Pacman Position: (%d, %d)", stats.pacmanPos.x, stats.pacmanPos.y);
    mvprintw(y + 2, x, "Score: %d", stats.score);
    mvprintw(y + 3, x, "Lives: %d", stats.lives);
    mvprintw(y + 4, x, "Power Mode: %s", stats.powerMode ? "ACTIVE" : "INACTIVE");

    if (stats.powerMode) {
        mvprintw(y + 5, x, "Power Timer: %d", stats.powerModeTimer);
    }

    mvprintw(y + 6, x, "FPS: %.1f", stats.fps);

    mvprintw(y + 7, x, "Ghost Positions:");
    for (size_t i = 0; i < stats.ghostPositions.size() && i < 4; i++) {
        mvprintw(y + 8 + i, x + 2, "Ghost %zu: (%d, %d)",
                i + 1, stats.ghostPositions[i].x, stats.ghostPositions[i].y);
    }
}