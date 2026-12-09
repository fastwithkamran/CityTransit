#pragma once
#include <string>
#include <vector>

struct DijkstraResult
{
    std::vector<int> exploredOrder; // order in which nodes explore
    std::vector<int> path;          // shoreted path
    double distance;
    bool reachable;
};

DijkstraResult dijkstra(int source, int destination);
// Find the unvisited vertex with minimum distance
int minDistance(double dist[], bool visited[]);
// returns the name of a road id
std::string nameOfRoad(int r);
