#include "../../include/algorithms/AStar.hpp"
#include <algorithm>
#include <unordered_set>
#include <cmath>

namespace std {
    template<>
    struct hash<Vec2> {
        size_t operator()(const Vec2& v) const {
            return hash<int>()(v.x) ^ (hash<int>()(v.y) << 1);
        }
    };
}

AStarResult AStar::findPath(const GameMap& map, Vec2 start, Vec2 goal, const std::vector<Vec2>& obstacles) {
    AStarResult result;
    result.found = false;
    result.nodesExplored = 0;

    if (!map.isValidPosition(start) || !map.isValidPosition(goal)) {
        return result;
    }

    if (start == goal) {
        result.path = {start};
        result.found = true;
        return result;
    }

    std::unordered_set<Vec2> obstacleSet(obstacles.begin(), obstacles.end());

    std::priority_queue<AStarNode, std::vector<AStarNode>, NodeComparator> openSet;
    std::map<Vec2, AStarNode> allNodes;
    std::unordered_set<Vec2> closedSet;

    AStarNode startNode(start, 0, heuristic(start, goal));
    openSet.push(startNode);
    allNodes[start] = startNode;

    while (!openSet.empty()) {
        AStarNode current = openSet.top();
        openSet.pop();

        if (closedSet.count(current.pos)) {
            continue;
        }

        closedSet.insert(current.pos);
        result.closedSet.push_back(current.pos);
        result.nodesExplored++;

        if (current.pos == goal) {
            result.found = true;

            // Reconstruct path
            Vec2 pathNode = goal;
            while (pathNode != Vec2(-1, -1)) {
                result.path.push_back(pathNode);
                if (allNodes.count(pathNode)) {
                    pathNode = allNodes[pathNode].parent;
                } else {
                    break;
                }
            }
            std::reverse(result.path.begin(), result.path.end());
            break;
        }

        std::vector<Vec2> neighbors = map.getNeighbors(current.pos);
        for (const Vec2& neighbor : neighbors) {
            if (closedSet.count(neighbor) || obstacleSet.count(neighbor)) {
                continue;
            }

            float tentativeG = current.gCost + 1.0f;
            float h = heuristic(neighbor, goal);

            if (!allNodes.count(neighbor) || tentativeG < allNodes[neighbor].gCost) {
                AStarNode neighborNode(neighbor, tentativeG, h, current.pos);
                allNodes[neighbor] = neighborNode;
                openSet.push(neighborNode);
                result.openSet.push_back(neighbor);
                result.costs[neighbor] = tentativeG;
            }
        }
    }

    return result;
}

float AStar::heuristic(const Vec2& a, const Vec2& b) {
    return static_cast<float>(a.manhattanDistance(b));
}