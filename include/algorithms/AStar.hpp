#pragma once
#include "../core/Vec2.hpp"
#include "../core/GameState.hpp"
#include <vector>
#include <map>
#include <queue>
#include <functional>

struct AStarNode {
    Vec2 pos;
    float gCost;
    float hCost;
    float fCost() const { return gCost + hCost; }
    Vec2 parent;
    bool visited = false;

    AStarNode() : pos(Vec2(0, 0)), gCost(0), hCost(0), parent(Vec2(-1, -1)) {}
    AStarNode(Vec2 pos, float g, float h, Vec2 parent = Vec2(-1, -1))
        : pos(pos), gCost(g), hCost(h), parent(parent) {}
};

struct AStarResult {
    std::vector<Vec2> path;
    std::vector<Vec2> openSet;
    std::vector<Vec2> closedSet;
    std::map<Vec2, float> costs;
    bool found;
    int nodesExplored;
};

class AStar {
public:
    static AStarResult findPath(const GameMap& map, Vec2 start, Vec2 goal,
                               const std::vector<Vec2>& obstacles = {});

    static float heuristic(const Vec2& a, const Vec2& b);

private:
    struct NodeComparator {
        bool operator()(const AStarNode& a, const AStarNode& b) {
            return a.fCost() > b.fCost();
        }
    };
};