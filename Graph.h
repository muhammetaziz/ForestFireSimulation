#pragma once

#include "Models.h"
#include <vector>

class Graph
{
public:
    explicit Graph(int nodeCount);

    bool AddEdge(int from, int to, double distance);

    void CalculateShortestPaths();

    double GetDistance(int from, int to) const;

    std::vector<int> GetPath(int from, int to) const;

    int Size() const;

private:
    static constexpr double INF = 1e15;

    std::vector<std::vector<double>> distances;
    std::vector<std::vector<int>> next;
};