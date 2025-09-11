# Technical Pacman - Pacman for Nerds

A technical implementation of Pacman in C++ with real-time debugging visualizations and a plugin system for analyzing game algorithms.

## Features

### Core Game
- Classic Pacman gameplay with modern C++ implementation
- Ncurses-based terminal rendering
- Real-time game state updates

### Technical Debug Features
- **A* Pathfinding Visualization**: See the algorithm find optimal paths to food
- **Ghost AI Analysis**: Real-time display of ghost behavior, modes, and decision-making
- **Game Statistics**: Live FPS, position tracking, and game state monitoring
- **Plugin System**: Modular debug components that can be toggled on/off

### Plugin System
The game features a flexible plugin architecture for debugging:
- `PathfindingPlugin`: Visualizes A* algorithm with open/closed sets and optimal paths
- `StatsPlugin`: Displays real-time game statistics and performance metrics
- `GhostAIPlugin`: Shows ghost AI decision-making, target selection, and pathfinding

## Building

### Prerequisites
- CMake 3.16+
- C++17 compatible compiler (GCC/Clang)
- ncurses development libraries

### Ubuntu/Debian
```bash
sudo apt-get install build-essential cmake libncurses-dev pkg-config
```

### Fedora/RHEL
```bash
sudo dnf install gcc-c++ cmake ncurses-devel pkgconfig
```

### Build Instructions
```bash
mkdir build
cd build
cmake ..
make
```

## Running

```bash
./TechnicalPacman
```

## Controls

- **WASD** or **Arrow Keys**: Move Pacman
- **Q**: Quit game
- **1**: Toggle Pathfinding Visualizer
- **2**: Toggle Game Statistics
- **3**: Toggle Ghost AI Debugger

## Technical Details

### Architecture
- **Core Engine**: Game state management, entity system
- **Algorithms**: A* pathfinding and Kruskal's maze generation
- **Rendering**: Efficient ncurses-based terminal graphics
- **Plugin System**: Runtime-configurable debug modules

### A* Pathfinding
The pathfinding system implements:
- Manhattan distance heuristic
- Real-time obstacle avoidance (ghosts)
- Visual representation of search space
- Performance metrics (nodes explored, path length)

### Maze Generation (Kruskal's Algorithm)
Dynamic maze generation system using:
- **Kruskal's Minimum Spanning Tree**: Creates unique maze layouts every game
- **Random Edge Weights**: Ensures different maze patterns each time
- **Union-Find Data Structure**: Efficiently detects cycles during maze construction
- **Procedural Element Placement**: Automatic dot and power pellet distribution
- **Ghost Spawn Positioning**: Central spawn area creation in generated mazes

### Ghost AI
Each ghost features:
- Multiple behavior modes (Chase, Scatter, Frightened)
- Dynamic target selection
- Real-time pathfinding to targets
- Individual AI state visualization

## Code Structure

```
include/
├── core/           # Core game systems
├── algorithms/     # Pathfinding, maze generation, and AI algorithms
└── plugins/        # Debug visualization plugins

src/
├── core/           # Implementation of core systems
├── algorithms/     # Algorithm implementations (A*, Kruskal's)
├── plugins/        # Plugin implementations
└── main.cpp        # Entry point
```

## Extending the Game

### Adding New Plugins

1. Inherit from `DebugPlugin`
2. Implement required methods:
   - `update(const GameState&)`
   - `render(int x, int y, int width, int height)`
   - `getName()`
3. Register in `Game::initializePlugins()`

### Example Plugin
```cpp
class MyPlugin : public DebugPlugin {
public:
    void update(const GameState& gameState) override {
        // Analyze game state
    }

    void render(int x, int y, int width, int height) override {
        mvprintw(y, x, "My Debug Info");
    }

    std::string getName() const override {
        return "My Plugin";
    }
};
```

## License

MIT License - Feel free to use for educational purposes.