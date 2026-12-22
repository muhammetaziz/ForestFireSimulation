#include "Models.h"
#include "CsvDataLoader.h"
#include "Graph.h"
#include "RouteOptimizer.h"

#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <stdexcept>

using namespace std;

void PrintRoute(
    const RouteResult& result,
    const vector<Node>& nodes)
{
    if (!result.valid)
    {
        cout << "Route could not be calculated.\n";
        return;
    }

    for (size_t i = 0; i < result.route.size(); i++)
    {
        int id = result.route[i];

        cout << nodes[id].name;

        if (i + 1 < result.route.size())
            cout << " -> ";
    }

    cout << '\n';
}

void PrintResult(
    const string& title,
    const RouteResult& result,
    const vector<Node>& nodes)
{
    cout << "\n========================================\n";
    cout << title << '\n';
    cout << "========================================\n";

    if (!result.valid)
    {
        cout << "No valid route found.\n";
        return;
    }

    cout << "Visit route       : ";
    PrintRoute(result, nodes);

    cout << fixed << setprecision(2);

    cout << "Total distance    : "
        << result.totalDistance << " km\n";

    cout << "Estimated fuel    : "
        << result.fuel << " L\n";

    cout << "Estimated water   : "
        << result.water << " L\n";

    cout << "Suppression time  : "
        << result.suppressionTime << " minutes\n";

    cout << "Fire zones visited: ";

    int fireCount = 0;

    for (int id : result.route)
    {
        if (nodes[id].type == NodeType::Fire)
            fireCount++;
    }

    cout << fireCount << '\n';
}

int main()
{
    cout << "============================================\n";
    cout << "          FOREST FIRE OPTIMIZER 2.0\n";
    cout << "============================================\n";

    vector<Node> nodes;
    vector<Edge> edges;

    if (!CsvDataLoader::LoadNodes(
        "Data/nodes.csv", nodes))
    {
        cout << "Node data loading failed.\n";
        return 1;
    }

    if (!CsvDataLoader::LoadEdges(
        "Data/edges.csv", edges))
    {
        cout << "Edge data loading failed.\n";
        return 1;
    }

    // Node ID deðerleri 0'dan baþlayarak sýralý olmalý.
    sort(
        nodes.begin(),
        nodes.end(),
        [](const Node& a, const Node& b)
        {
            return a.id < b.id;
        }
    );

    for (size_t i = 0; i < nodes.size(); i++)
    {
        if (nodes[i].id != static_cast<int>(i))
        {
            cout << "Node IDs must be sequential.\n";
            return 1;
        }
    }

    int baseCount = 0;
    int fireCount = 0;

    int baseId = -1;

    for (const auto& node : nodes)
    {
        if (node.type == NodeType::Base)
        {
            baseCount++;
            baseId = node.id;
        }

        if (node.type == NodeType::Fire)
            fireCount++;
    }

    if (baseCount != 1 || fireCount == 0)
    {
        cout << "Invalid base or fire zone count.\n";
        return 1;
    }

    Graph graph(static_cast<int>(nodes.size()));

    for (const auto& edge : edges)
    {
        if (!graph.AddEdge(
            edge.from,
            edge.to,
            edge.distance))
        {
            cout << "Invalid edge detected: "
                << edge.from << " -> "
                << edge.to << '\n';

            return 1;
        }
    }

    cout << "\nGraph nodes : " << nodes.size();
    cout << "\nFire zones  : " << fireCount;
    cout << "\nEdges       : " << edges.size();

    cout << "\n\nCalculating shortest paths...\n";

    graph.CalculateShortestPaths();

    // Her yangýn bölgesinin merkezden eriþilebilir
    // olduðunu kontrol et.
    for (const auto& node : nodes)
    {
        if (node.type == NodeType::Fire)
        {
            if (graph.GetDistance(baseId, node.id) >= 1e15)
            {
                cout << "Unreachable fire zone: "
                    << node.name << '\n';

                return 1;
            }
        }
    }

    RouteOptimizer optimizer(
        graph,
        nodes,
        baseId
    );

    cout << "\nCalculating Held-Karp optimal route...\n";

    RouteResult optimal =
        optimizer.SolveHeldKarp();

    cout << "Calculating Nearest Neighbor route...\n";

    RouteResult nearest =
        optimizer.SolveNearestNeighbor();

    PrintResult(
        "HELD-KARP - OPTIMAL ROUTE",
        optimal,
        nodes
    );

    PrintResult(
        "NEAREST NEIGHBOR - COMPARISON",
        nearest,
        nodes
    );

    if (optimal.valid && nearest.valid)
    {
        double difference =
            nearest.totalDistance -
            optimal.totalDistance;

        double improvement = 0;

        if (nearest.totalDistance > 0)
        {
            improvement =
                (difference / nearest.totalDistance) * 100.0;
        }

        cout << "\n========================================\n";
        cout << "       ALGORITHM COMPARISON\n";
        cout << "========================================\n";

        cout << fixed << setprecision(2);

        cout << "Held-Karp distance : "
            << optimal.totalDistance << " km\n";

        cout << "Nearest Neighbor   : "
            << nearest.totalDistance << " km\n";

        cout << "Distance difference: "
            << difference << " km\n";

        cout << "Improvement        : "
            << improvement << "%\n";
    }

    cout << "\n========================================\n";
    cout << "Simulation completed.\n";
    cout << "========================================\n";

    return 0;
}