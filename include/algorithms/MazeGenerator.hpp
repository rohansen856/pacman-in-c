#pragma once
#include "../core/Vec2.hpp"
#include "../core/GameState.hpp"
#include <vector>
#include <random>

struct Edge {
    Vec2 cell1;
    Vec2 cell2;
    int weight;

    Edge(Vec2 c1, Vec2 c2, int w) : cell1(c1), cell2(c2), weight(w) {}

    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

class UnionFind {
public:
    UnionFind(int size);
    int find(int x);
    bool unite(int x, int y);
    bool connected(int x, int y);

private:
    std::vector<int> parent;
    std::vector<int> rank;
};

class MazeGenerator {
public:
    MazeGenerator(int width, int height);

    std::unique_ptr<GameMap> generateMaze();
    void setRandomSeed(unsigned int seed = 0);

private:
    int width, height;
    std::mt19937 rng;

    // Convert 2D coordinates to 1D index for UnionFind
    int coordToIndex(const Vec2& pos) const;
    Vec2 indexToCoord(int index) const;

    // Generate all possible edges with random weights
    std::vector<Edge> generateEdges();

    // Check if position is valid cell (odd coordinates for maze generation)
    bool isValidCell(const Vec2& pos) const;

    // Get neighboring cells (2 units away for maze generation)
    std::vector<Vec2> getNeighborCells(const Vec2& pos) const;

    // Add dots and power pellets to the maze
    void addGameElements(GameMap& map);

    // Add ghost spawn area
    void addGhostSpawn(GameMap& map);
};