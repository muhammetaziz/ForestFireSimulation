#pragma once

#include "Models.h"
#include "Graph.h"

#include <vector>

class RouteOptimizer
{
public:
    RouteOptimizer(
        const Graph& graph,
        const std::vector<Node>& nodes,
        int baseId
    );

    RouteResult SolveHeldKarp() const;

    RouteResult SolveNearestNeighbor() const;

private:
    const Graph& graph;
    const std::vector<Node>& nodes;
    int baseId;

    std::vector<int> GetFireNodeIds() const;

    RouteResult BuildResult(
        const std::vector<int>& visitOrder
    ) const;
};