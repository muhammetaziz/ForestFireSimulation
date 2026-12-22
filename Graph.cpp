#include "Graph.h"

#include <stdexcept>

Graph::Graph(int nodeCount)
{
    distances.assign(
        nodeCount,
        std::vector<double>(nodeCount, INF)
    );

    next.assign(
        nodeCount,
        std::vector<int>(nodeCount, -1)
    );

    for (int i = 0; i < nodeCount; i++)
    {
        distances[i][i] = 0;
        next[i][i] = i;
    }
}

bool Graph::AddEdge(
    int from,
    int to,
    double distance)
{
    if (from < 0 || to < 0 ||
        from >= Size() || to >= Size() ||
        from == to || distance <= 0)
    {
        return false;
    }

    distances[from][to] = distance;
    distances[to][from] = distance;

    next[from][to] = to;
    next[to][from] = from;

    return true;
}

void Graph::CalculateShortestPaths()
{
    int n = Size();

    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (distances[i][k] >= INF ||
                    distances[k][j] >= INF)
                    continue;

                double candidate =
                    distances[i][k] + distances[k][j];

                if (candidate < distances[i][j])
                {
                    distances[i][j] = candidate;
                    next[i][j] = next[i][k];
                }
            }
        }
    }
}

double Graph::GetDistance(int from, int to) const
{
    if (from < 0 || to < 0 ||
        from >= Size() || to >= Size())
        return INF;

    return distances[from][to];
}

std::vector<int> Graph::GetPath(
    int from,
    int to) const
{
    std::vector<int> path;

    if (from < 0 || to < 0 ||
        from >= Size() || to >= Size() ||
        next[from][to] == -1)
        return path;

    int current = from;
    path.push_back(current);

    while (current != to)
    {
        current = next[current][to];

        if (current == -1 || path.size() > Size() + 1)
            return {};

        path.push_back(current);
    }

    return path;
}

int Graph::Size() const
{
    return static_cast<int>(distances.size());
}