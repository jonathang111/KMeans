#pragma once
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

#include "../Helpers/Point.h"
#include "../Helpers/Types.h"

namespace Parser{
    std::vector<Point> parseFile(const std::string& filename);
    bool outputFile(const std::string& filename, 
                     const std::vector<Point>& points, 
                     const std::vector<$32>& assignment);
                     
}; 