#pragma once
#include "GameState.hpp"
#include "Renderer.hpp"
#include <memory>

class Game {
public:
    Game();
    ~Game();

    bool initialize();
    void run();
    void cleanup();

private:
    std::unique_ptr<GameState> gameState;
    std::unique_ptr<Renderer> renderer;
    bool running;

    void handleInput();
    void update();
    void render();

    void loadDefaultMap();
    void initializePlugins();

    Direction getDirectionFromKey(int key);
};