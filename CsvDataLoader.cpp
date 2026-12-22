#include "CsvDataLoader.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

std::vector<std::string> CsvDataLoader::Split(
    const std::string& line)
{
    std::vector<std::string> result;
    std::stringstream ss(line);
    std::string value;

    while (std::getline(ss, value, ','))
        result.push_back(value);

    return result;
}

bool CsvDataLoader::LoadNodes(
    const std::string& path,
    std::vector<Node>& nodes)
{
    std::ifstream file(path);

    if (!file.is_open())
    {
        std::cerr << "Node CSV cannot be opened: "
            << path << '\n';
        return false;
    }

    std::string line;
    std::getline(file, line);

    try
    {
        while (std::getline(file, line))
        {
            if (line.empty())
                continue;

            auto fields = Split(line);

            if (fields.size() != 8)
                throw std::runtime_error(
                    "Invalid node CSV column count.");

            Node node;

            node.id = std::stoi(fields[0]);
            node.name = fields[1];

            if (fields[2] == "BASE")
                node.type = NodeType::Base;
            else if (fields[2] == "FIRE")
                node.type = NodeType::Fire;
            else if (fields[2] == "TRANSIT")
                node.type = NodeType::Transit;
            else
                throw std::runtime_error(
                    "Unknown node type: " + fields[2]);

            node.severity = std::stoi(fields[3]);
            node.x = std::stod(fields[4]);
            node.y = std::stod(fields[5]);
            node.waterPerSeverity = std::stod(fields[6]);
            node.timePerSeverity = std::stod(fields[7]);

            if (node.id < 0 ||
                node.severity < 0 ||
                node.severity > 5 ||
                node.waterPerSeverity < 0 ||
                node.timePerSeverity < 0)
            {
                throw std::runtime_error(
                    "Invalid node values.");
            }

            nodes.push_back(node);
        }
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Node CSV error: "
            << ex.what() << '\n';
        return false;
    }

    return !nodes.empty();
}

bool CsvDataLoader::LoadEdges(
    const std::string& path,
    std::vector<Edge>& edges)
{
    std::ifstream file(path);

    if (!file.is_open())
    {
        std::cerr << "Edge CSV cannot be opened: "
            << path << '\n';
        return false;
    }

    std::string line;
    std::getline(file, line);

    try
    {
        while (std::getline(file, line))
        {
            if (line.empty())
                continue;

            auto fields = Split(line);

            if (fields.size() != 3)
                throw std::runtime_error(
                    "Invalid edge CSV column count.");

            Edge edge;

            edge.from = std::stoi(fields[0]);
            edge.to = std::stoi(fields[1]);
            edge.distance = std::stod(fields[2]);

            if (edge.from < 0 ||
                edge.to < 0 ||
                edge.from == edge.to ||
                edge.distance <= 0)
            {
                throw std::runtime_error(
                    "Invalid edge values.");
            }

            edges.push_back(edge);
        }
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Edge CSV error: "
            << ex.what() << '\n';
        return false;
    }

    return !edges.empty();
}