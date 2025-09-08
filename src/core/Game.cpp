#include "../../include/core/Game.hpp"
#include "../../include/core/PluginSystem.hpp"
#include "../../include/plugins/PathfindingPlugin.hpp"
#include "../../include/plugins/StatsPlugin.hpp"
#include "../../include/plugins/GhostAIPlugin.hpp"
#include <chrono>
#include <thread>

Game::Game() : running(false) {
    gameState = std::make_unique<GameState>();
    renderer = std::make_unique<Renderer>();
}

Game::~Game() {
    cleanup();
}

bool Game::initialize() {
    if (!renderer->initialize()) {
        return false;
    }

    loadDefaultMap();
    initializePlugins();

    running = true;
    return true;
}

void Game::loadDefaultMap() {
    std::vector<std::string> mapData = {
        "########################",
        "#..........##..........#",
        "#.##.#####.##.#####.##.#",
        "#o##.......##.......##o#",
        "#.##.##.########.##.##.#",
        "#....##....##....##....#",
        "######.###.##.###.######",
        "######.###.##.###.######",
        "######.##......##.######",
        "######.##.G##G.##.######",
        ".......... G G..........",
        "######.##.G##G.##.######",
        "######.##......##.######",
        "######.##.######.##.####",
        "#..........##..........#",
        "#.##.#####.##.#####.##.#",
        "#..#.......##.......#..#",
        "##.#.##.########.##.#.##",
        "#....##....##....##....#",
        "#.######.##.##.######.#",
        "#o...................o#",
        "########################"
    };

    gameState->map = std::make_unique<GameMap>(24, 22);
    gameState->map->loadMap(mapData);

    gameState->pacmanPos = Vec2(1, 1);
    gameState->ghostPositions = {
        Vec2(11, 9), Vec2(12, 9), Vec2(11, 10), Vec2(12, 10)
    };
}

void Game::initializePlugins() {
    auto& pluginSystem = PluginSystem::getInstance();

    pluginSystem.registerPlugin(std::make_unique<PathfindingPlugin>());
    pluginSystem.registerPlugin(std::make_unique<StatsPlugin>());
    pluginSystem.registerPlugin(std::make_unique<GhostAIPlugin>());
}

void Game::run() {
    auto lastUpdate = std::chrono::steady_clock::now();
    const auto targetFrameTime = std::chrono::milliseconds(100);

    while (running) {
        auto now = std::chrono::steady_clock::now();
        auto deltaTime = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastUpdate);

        handleInput();

        if (deltaTime >= targetFrameTime) {
            update();
            render();
            lastUpdate = now;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

void Game::handleInput() {
    int key = renderer->getKey();

    if (key != ERR) {
        switch (key) {
            case 'q':
            case 'Q':
                running = false;
                break;

            case '1':
                PluginSystem::getInstance().togglePlugin("Pathfinding Visualizer");
                break;

            case '2':
                PluginSystem::getInstance().togglePlugin("Game Statistics");
                break;

            case '3':
                PluginSystem::getInstance().togglePlugin("Ghost AI Debugger");
                break;

            default: {
                Direction dir = getDirectionFromKey(key);
                if (dir != Direction::NONE) {
                    gameState->movePacman(dir);
                }
                break;
            }
        }
    }
}

Direction Game::getDirectionFromKey(int key) {
    switch (key) {
        case 'w':
        case 'W':
        case KEY_UP:
            return Direction::UP;

        case 's':
        case 'S':
        case KEY_DOWN:
            return Direction::DOWN;

        case 'a':
        case 'A':
        case KEY_LEFT:
            return Direction::LEFT;

        case 'd':
        case 'D':
        case KEY_RIGHT:
            return Direction::RIGHT;

        default:
            return Direction::NONE;
    }
}

void Game::update() {
    gameState->update();
    PluginSystem::getInstance().updatePlugins(*gameState);
}

void Game::render() {
    renderer->render(*gameState);
}

void Game::cleanup() {
    renderer.reset();
}