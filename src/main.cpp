#include "../include/core/Game.hpp"
#include <iostream>

int main() {
    Game game;

    if (!game.initialize()) {
        std::cerr << "Failed to initialize game!" << std::endl;
        return 1;
    }

    std::cout << "Starting Technical Pacman..." << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  WASD or Arrow Keys: Move Pacman" << std::endl;
    std::cout << "  Q: Quit" << std::endl;
    std::cout << "  1: Toggle Pathfinding Visualizer" << std::endl;
    std::cout << "  2: Toggle Game Statistics" << std::endl;
    std::cout << "  3: Toggle Ghost AI Debugger" << std::endl;
    std::cout << std::endl;
    std::cout << "Press any key to start..." << std::endl;
    std::cin.get();

    game.run();
    game.cleanup();

    return 0;
}