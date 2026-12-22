#include "RouteOptimizer.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <cstdint>

RouteOptimizer::RouteOptimizer(
    const Graph& graph,
    const std::vector<Node>& nodes,
    int baseId)
    : graph(graph), nodes(nodes), baseId(baseId)
{
}

std::vector<int> RouteOptimizer::GetFireNodeIds() const
{
    std::vector<int> fires;

    for (const auto& node : nodes)
    {
        if (node.type == NodeType::Fire)
            fires.push_back(node.id);
    }

    return fires;
}

RouteResult RouteOptimizer::BuildResult(
    const std::vector<int>& visitOrder) const
{
    RouteResult result;

    if (visitOrder.empty())
        return result;

    std::vector<int> completeRoute;

    completeRoute.push_back(baseId);

    for (int destination : visitOrder)
    {
        int current = completeRoute.back();

        auto segment = graph.GetPath(current, destination);

        if (segment.empty())
            return result;

        completeRoute.insert(
            completeRoute.end(),
            segment.begin() + 1,
            segment.end()
        );
    }

    auto returnPath = graph.GetPath(
        completeRoute.back(),
        baseId
    );

    if (returnPath.empty())
        return result;

    completeRoute.insert(
        completeRoute.end(),
        returnPath.begin() + 1,
        returnPath.end()
    );

    // Rota üzerindeki tüm baðlantýlarýn mesafesini hesapla.
    for (size_t i = 1; i < completeRoute.size(); i++)
    {
        double distance = graph.GetDistance(
            completeRoute[i - 1],
            completeRoute[i]
        );

        // Floyd-Warshall sonrasý bu deðerler en kýsa
        // mesafe olduðundan ara düðümler için doðrudan
        // mesafe toplamý kullanýlamaz. Ziyaret sýrasýndaki
        // hedefler üzerinden aþaðýda hesaplanýr.
    }

    result.totalDistance = 0;

    int previous = baseId;

    for (int fireId : visitOrder)
    {
        result.totalDistance +=
            graph.GetDistance(previous, fireId);

        previous = fireId;
    }

    result.totalDistance +=
        graph.GetDistance(previous, baseId);

    // Her yangýn bölgesi yalnýzca bir kez kaynak ihtiyacýna dahil edilir.
    for (int fireId : visitOrder)
    {
        const Node& node = nodes[fireId];

        result.water +=
            node.severity * node.waterPerSeverity;

        result.suppressionTime +=
            node.severity * node.timePerSeverity;
    }

    // Örnek yakýt katsayýsý: 0.60 litre/km.
    result.fuel = result.totalDistance * 0.60;

    result.route = completeRoute;
    result.valid = true;

    return result;
}

RouteResult RouteOptimizer::SolveHeldKarp() const
{
    auto fires = GetFireNodeIds();

    const int n = static_cast<int>(fires.size());

    // Bu uygulamada Held-Karp için güvenli sýnýr.
    if (n == 0 || n > 20)
        return {};

    const uint32_t stateCount = 1u << n;

    const double INF =
        std::numeric_limits<double>::infinity();

    std::vector<std::vector<double>> dp(
        stateCount,
        std::vector<double>(n, INF)
    );

    std::vector<std::vector<int>> parent(
        stateCount,
        std::vector<int>(n, -1)
    );

    // Baþlangýç: B0 -> yangýn noktasý
    for (int i = 0; i < n; i++)
    {
        dp[1u << i][i] =
            graph.GetDistance(baseId, fires[i]);
    }

    // Held-Karp dinamik programlama.
    for (uint32_t mask = 1; mask < stateCount; mask++)
    {
        for (int last = 0; last < n; last++)
        {
            if (!(mask & (1u << last)))
                continue;

            if (!std::isfinite(dp[mask][last]))
                continue;

            for (int next = 0; next < n; next++)
            {
                if (mask & (1u << next))
                    continue;

                double distance =
                    graph.GetDistance(
                        fires[last],
                        fires[next]
                    );

                if (!std::isfinite(distance))
                    continue;

                uint32_t newMask =
                    mask | (1u << next);

                double candidate =
                    dp[mask][last] + distance;

                if (candidate < dp[newMask][next])
                {
                    dp[newMask][next] = candidate;
                    parent[newMask][next] = last;
                }
            }
        }
    }

    // Tüm yangýnlarý ziyaret ettikten sonra merkeze dön.
    uint32_t fullMask = stateCount - 1;

    double bestCost = INF;
    int bestLast = -1;

    for (int last = 0; last < n; last++)
    {
        double returnDistance =
            graph.GetDistance(fires[last], baseId);

        double candidate =
            dp[fullMask][last] + returnDistance;

        if (candidate < bestCost)
        {
            bestCost = candidate;
            bestLast = last;
        }
    }

    if (bestLast == -1 || !std::isfinite(bestCost))
        return {};

    // Rota sýrasýný geri oluþtur.
    std::vector<int> visitOrder;

    uint32_t mask = fullMask;
    int current = bestLast;

    while (current != -1)
    {
        visitOrder.push_back(fires[current]);

        int previous = parent[mask][current];

        mask ^= (1u << current);
        current = previous;
    }

    std::reverse(
        visitOrder.begin(),
        visitOrder.end()
    );

    return BuildResult(visitOrder);
}

RouteResult RouteOptimizer::SolveNearestNeighbor() const
{
    auto fires = GetFireNodeIds();

    if (fires.empty())
        return {};

    std::vector<bool> visited(nodes.size(), false);

    std::vector<int> order;

    int current = baseId;

    for (size_t step = 0; step < fires.size(); step++)
    {
        int nearest = -1;
        double bestDistance =
            std::numeric_limits<double>::infinity();

        for (int fireId : fires)
        {
            if (visited[fireId])
                continue;

            double distance =
                graph.GetDistance(current, fireId);

            if (distance < bestDistance)
            {
                bestDistance = distance;
                nearest = fireId;
            }
        }

        if (nearest == -1 ||
            !std::isfinite(bestDistance))
            return {};

        visited[nearest] = true;
        order.push_back(nearest);
        current = nearest;
    }

    return BuildResult(order);
}