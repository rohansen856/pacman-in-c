#include "../../include/algorithms/MazeGenerator.hpp"
#include <algorithm>
#include <chrono>

// UnionFind implementation
UnionFind::UnionFind(int size) : parent(size), rank(size, 0) {
    for (int i = 0; i < size; i++) {
        parent[i] = i;
    }
}

int UnionFind::find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]); // Path compression
    }
    return parent[x];
}

bool UnionFind::unite(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == rootY) return false;

    // Union by rank
    if (rank[rootX] < rank[rootY]) {
        parent[rootX] = rootY;
    } else if (rank[rootX] > rank[rootY]) {
        parent[rootY] = rootX;
    } else {
        parent[rootY] = rootX;
        rank[rootX]++;
    }
    return true;
}

bool UnionFind::connected(int x, int y) {
    return find(x) == find(y);
}

// MazeGenerator implementation
MazeGenerator::MazeGenerator(int width, int height) : width(width), height(height) {
    setRandomSeed();
}

void MazeGenerator::setRandomSeed(unsigned int seed) {
    if (seed == 0) {
        seed = static_cast<unsigned int>(std::chrono::steady_clock::now().time_since_epoch().count());
    }
    rng.seed(seed);
}

std::unique_ptr<GameMap> MazeGenerator::generateMaze() {
    auto map = std::make_unique<GameMap>(width, height);

    // Initialize maze with all walls
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            map->setCell(x, y, CellType::WALL);
        }
    }

    // Create cells at odd coordinates (leaving space for walls)
    std::vector<Vec2> cells;
    for (int y = 1; y < height; y += 2) {
        for (int x = 1; x < width; x += 2) {
            map->setCell(x, y, CellType::EMPTY);
            cells.push_back(Vec2(x, y));
        }
    }

    // Generate edges with random weights
    std::vector<Edge> edges = generateEdges();

    // Sort edges by weight (Kruskal's algorithm)
    std::sort(edges.begin(), edges.end());

    // Use Union-Find to build minimum spanning tree
    UnionFind uf(cells.size());

    for (const Edge& edge : edges) {
        int index1 = coordToIndex(edge.cell1);
        int index2 = coordToIndex(edge.cell2);

        if (uf.unite(index1, index2)) {
            // Remove wall between the two cells
            Vec2 wallPos = Vec2(
                (edge.cell1.x + edge.cell2.x) / 2,
                (edge.cell1.y + edge.cell2.y) / 2
            );
            map->setCell(wallPos.x, wallPos.y, CellType::EMPTY);
        }
    }

    // Add game elements
    addGameElements(*map);
    addGhostSpawn(*map);

    return map;
}

int MazeGenerator::coordToIndex(const Vec2& pos) const {
    int cellX = (pos.x - 1) / 2;
    int cellY = (pos.y - 1) / 2;
    int cellsPerRow = (width - 1) / 2;
    return cellY * cellsPerRow + cellX;
}

Vec2 MazeGenerator::indexToCoord(int index) const {
    int cellsPerRow = (width - 1) / 2;
    int cellY = index / cellsPerRow;
    int cellX = index % cellsPerRow;
    return Vec2(cellX * 2 + 1, cellY * 2 + 1);
}

std::vector<Edge> MazeGenerator::generateEdges() {
    std::vector<Edge> edges;
    std::uniform_int_distribution<int> weightDist(1, 1000);

    for (int y = 1; y < height; y += 2) {
        for (int x = 1; x < width; x += 2) {
            Vec2 current(x, y);
            std::vector<Vec2> neighbors = getNeighborCells(current);

            for (const Vec2& neighbor : neighbors) {
                // Only add each edge once (avoid duplicates)
                if (current.x < neighbor.x || current.y < neighbor.y) {
                    int weight = weightDist(rng);
                    edges.emplace_back(current, neighbor, weight);
                }
            }
        }
    }

    return edges;
}

bool MazeGenerator::isValidCell(const Vec2& pos) const {
    return pos.x > 0 && pos.x < width - 1 &&
           pos.y > 0 && pos.y < height - 1 &&
           pos.x % 2 == 1 && pos.y % 2 == 1;
}

std::vector<Vec2> MazeGenerator::getNeighborCells(const Vec2& pos) const {
    std::vector<Vec2> neighbors;
    Vec2 directions[] = {{0, -2}, {0, 2}, {-2, 0}, {2, 0}};

    for (const Vec2& dir : directions) {
        Vec2 neighbor = pos + dir;
        if (isValidCell(neighbor)) {
            neighbors.push_back(neighbor);
        }
    }

    return neighbors;
}

void MazeGenerator::addGameElements(GameMap& map) {
    std::uniform_int_distribution<int> dotChance(1, 100);
    std::uniform_int_distribution<int> pelletChance(1, 100);

    // Add dots to empty spaces
    for (int y = 1; y < height; y += 2) {
        for (int x = 1; x < width; x += 2) {
            if (map.getCell(x, y) == CellType::EMPTY) {
                // 70% chance for dots
                if (dotChance(rng) <= 70) {
                    map.setCell(x, y, CellType::DOT);
                }
            }
        }
    }

    // Add some dots to corridor spaces as well
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (map.getCell(x, y) == CellType::EMPTY) {
                // 40% chance for dots in corridors
                if (dotChance(rng) <= 40) {
                    map.setCell(x, y, CellType::DOT);
                }
            }
        }
    }

    // Add 4 power pellets at corners if possible
    std::vector<Vec2> corners = {
        Vec2(1, 1),
        Vec2(width - 2, 1),
        Vec2(1, height - 2),
        Vec2(width - 2, height - 2)
    };

    int pelletsAdded = 0;
    for (const Vec2& corner : corners) {
        if (pelletsAdded < 4 && map.getCell(corner) != CellType::WALL) {
            map.setCell(corner.x, corner.y, CellType::POWER_PELLET);
            pelletsAdded++;
        }
    }

    // If corners weren't suitable, add power pellets randomly
    while (pelletsAdded < 4) {
        int x = 1 + (rng() % (width - 2));
        int y = 1 + (rng() % (height - 2));

        if (map.getCell(x, y) == CellType::DOT || map.getCell(x, y) == CellType::EMPTY) {
            map.setCell(x, y, CellType::POWER_PELLET);
            pelletsAdded++;
        }
    }
}

void MazeGenerator::addGhostSpawn(GameMap& map) {
    // Find center area for ghost spawn
    int centerX = width / 2;
    int centerY = height / 2;

    // Create a small 3x3 ghost spawn area
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int x = centerX + dx;
            int y = centerY + dy;
            if (x >= 0 && x < width && y >= 0 && y < height) {
                map.setCell(x, y, CellType::GHOST_SPAWN);
            }
        }
    }
}