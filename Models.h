#pragma once

#include <string>
#include <vector>

enum class NodeType
{
    Base,
    Fire,
    Transit
};

struct Node
{
    int id{};
    std::string name;
    NodeType type{ NodeType::Transit };

    int severity{};
    double x{};
    double y{};

    double waterPerSeverity{ 1000.0 };
    double timePerSeverity{ 12.0 };
};

struct Edge
{
    int from{};
    int to{};
    double distance{};
};

struct RouteResult
{
    std::vector<int> route;
    double totalDistance{};
    double fuel{};
    double water{};
    double suppressionTime{};
    bool valid{ false };
};