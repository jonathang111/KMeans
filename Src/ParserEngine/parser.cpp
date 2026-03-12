#include "parser.h"

namespace Parser{
    std::vector<Point> parseFile(const std::string& filename){
        std::vector<Point> points;
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Unable to open file: " + filename);
        }

        std::string line;

        while (std::getline(file, line)) {
            std::stringstream ss(line);
            int num1, num2;
            if (ss >> num1 >> num2) {
                points.push_back(Point{static_cast<double>(num1), static_cast<double>(num2)});
            }
        }
        return points;
    }

    bool outputFile(const std::string& filename,
                    const std::vector<Point>& points,
                    const std::vector<$32>& assignment){
        if(points.size() != assignment.size()){
            return false;
        }

        std::ofstream out(filename);
        if(!out.is_open()){
            return false;
        }

        for(size_t i = 0; i < points.size(); ++i){
            out << static_cast<int>(points[i].x) << "\t" \
                << static_cast<int>(points[i].y) << "\t" \
                << assignment[i] << "\n";
        }
        return true;
    }
}