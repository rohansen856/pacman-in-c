#include "../../include/core/Renderer.hpp"
#include "../../include/core/PluginSystem.hpp"
#include <algorithm>

Renderer::Renderer() : initialized(false), screenWidth(0), screenHeight(0) {}

Renderer::~Renderer() {
    cleanup();
}

bool Renderer::initialize() {
    initscr();
    if (!has_colors()) {
        endwin();
        return false;
    }

    start_color();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(0);

    getmaxyx(stdscr, screenHeight, screenWidth);

    gameAreaWidth = std::min(screenWidth - 50, 40);
    gameAreaHeight = std::min(screenHeight - 5, 25);
    debugAreaX = gameAreaWidth + 2;
    debugAreaY = 0;

    initializeColors();

    initialized = true;
    return true;
}

void Renderer::initializeColors() {
    init_pair(COLOR_WALL, COLOR_BLUE, COLOR_BLUE);
    init_pair(COLOR_DOT, COLOR_YELLOW, COLOR_BLACK);
    init_pair(COLOR_POWER_PELLET, COLOR_WHITE, COLOR_BLACK);
    init_pair(COLOR_PACMAN, COLOR_YELLOW, COLOR_BLACK);
    init_pair(COLOR_GHOST, COLOR_RED, COLOR_BLACK);
    init_pair(COLOR_PATH, COLOR_GREEN, COLOR_BLACK);
    init_pair(COLOR_OPEN_NODE, COLOR_CYAN, COLOR_BLACK);
    init_pair(COLOR_CLOSED_NODE, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(COLOR_DEBUG_TEXT, COLOR_WHITE, COLOR_BLACK);
}

void Renderer::cleanup() {
    if (initialized) {
        endwin();
        initialized = false;
    }
}

void Renderer::clear() {
    erase();
}

void Renderer::render(const GameState& gameState) {
    clear();

    if (gameState.map) {
        renderMap(*gameState.map);
    }

    renderEntities(gameState);
    renderDebugOverlay(gameState);

    PluginSystem::getInstance().renderPlugins();

    mvprintw(screenHeight - 1, 0, "Controls: WASD=Move, Q=Quit, 1-9=Toggle Debug Plugins");

    present();
}

void Renderer::renderMap(const GameMap& map) {
    for (int y = 0; y < std::min(map.getHeight(), gameAreaHeight); y++) {
        for (int x = 0; x < std::min(map.getWidth(), gameAreaWidth); x++) {
            CellType cell = map.getCell(x, y);
            char ch = getCellChar(cell);
            int colorPair = getCellColor(cell);

            if (colorPair > 0) {
                attron(COLOR_PAIR(colorPair));
            }

            mvaddch(y, x, ch);

            if (colorPair > 0) {
                attroff(COLOR_PAIR(colorPair));
            }
        }
    }
}

void Renderer::renderEntities(const GameState& gameState) {
    attron(COLOR_PAIR(COLOR_PACMAN));
    mvaddch(gameState.pacmanPos.y, gameState.pacmanPos.x, 'P');
    attroff(COLOR_PAIR(COLOR_PACMAN));

    attron(COLOR_PAIR(COLOR_GHOST));
    for (size_t i = 0; i < gameState.ghostPositions.size(); i++) {
        const Vec2& ghost = gameState.ghostPositions[i];
        char ghostChar = 'G';
        if (gameState.powerMode) {
            ghostChar = 'g';
        }
        mvaddch(ghost.y, ghost.x, ghostChar);
    }
    attroff(COLOR_PAIR(COLOR_GHOST));
}

void Renderer::renderDebugOverlay(const GameState& gameState) {
    attron(COLOR_PAIR(COLOR_DEBUG_TEXT));

    mvprintw(0, debugAreaX, "=== PACMAN TECHNICAL DEBUG ===");
    mvprintw(2, debugAreaX, "Game State:");
    mvprintw(3, debugAreaX, "  Score: %d", gameState.score);
    mvprintw(4, debugAreaX, "  Lives: %d", gameState.lives);
    mvprintw(5, debugAreaX, "  Power Mode: %s", gameState.powerMode ? "ON" : "OFF");

    if (gameState.powerMode) {
        mvprintw(6, debugAreaX, "  Power Timer: %d", gameState.powerModeTimer);
    }

    attroff(COLOR_PAIR(COLOR_DEBUG_TEXT));
}

void Renderer::drawPathfindingVisualization(const std::vector<Vec2>& path,
                                           const std::vector<Vec2>& openSet,
                                           const std::vector<Vec2>& closedSet) {
    attron(COLOR_PAIR(COLOR_CLOSED_NODE));
    for (const Vec2& node : closedSet) {
        if (node.x >= 0 && node.x < gameAreaWidth && node.y >= 0 && node.y < gameAreaHeight) {
            mvaddch(node.y, node.x, '.');
        }
    }
    attroff(COLOR_PAIR(COLOR_CLOSED_NODE));

    attron(COLOR_PAIR(COLOR_OPEN_NODE));
    for (const Vec2& node : openSet) {
        if (node.x >= 0 && node.x < gameAreaWidth && node.y >= 0 && node.y < gameAreaHeight) {
            mvaddch(node.y, node.x, '?');
        }
    }
    attroff(COLOR_PAIR(COLOR_OPEN_NODE));

    attron(COLOR_PAIR(COLOR_PATH));
    for (const Vec2& node : path) {
        if (node.x >= 0 && node.x < gameAreaWidth && node.y >= 0 && node.y < gameAreaHeight) {
            mvaddch(node.y, node.x, '*');
        }
    }
    attroff(COLOR_PAIR(COLOR_PATH));
}

char Renderer::getCellChar(CellType type) const {
    switch (type) {
        case CellType::WALL: return '#';
        case CellType::DOT: return '.';
        case CellType::POWER_PELLET: return 'O';
        case CellType::GHOST_SPAWN: return ' ';
        default: return ' ';
    }
}

int Renderer::getCellColor(CellType type) const {
    switch (type) {
        case CellType::WALL: return COLOR_WALL;
        case CellType::DOT: return COLOR_DOT;
        case CellType::POWER_PELLET: return COLOR_POWER_PELLET;
        default: return 0;
    }
}

void Renderer::present() {
    refresh();
}

int Renderer::getKey() {
    return getch();
}