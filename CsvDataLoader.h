#pragma once

#include "Models.h"
#include <string>
#include <vector>

class CsvDataLoader
{
public:
    static bool LoadNodes(
        const std::string& path,
        std::vector<Node>& nodes
    );

    static bool LoadEdges(
        const std::string& path,
        std::vector<Edge>& edges
    );

private:
    static std::vector<std::string> Split(
        const std::string& line
    );
};