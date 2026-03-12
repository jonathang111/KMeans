#include <iostream>

#include "../Src/ParserEngine/parser.h"
int main(){
    auto points = Parser::parseFile("Tests/TestTextFiles/test1.txt");

    // simple demonstration: assign everything to cluster 1 or 2 manually
    std::vector<$32> assignment(points.size());
    for (size_t i = 0; i < points.size(); ++i) {
        assignment[i] = (i < points.size()/2) ? 1 : 2;
    }

    const std::string outFile = "Tests/TestTextFiles/output.txt";
    if (Parser::outputFile(outFile, points, assignment)) {
        std::cout << "wrote labeled data to " << outFile << "\n";
    } else {
        std::cerr << "failed to write output file\n";
    }

    // print on console as well
    for (size_t i = 0; i < points.size(); ++i) {
        std::cout << static_cast<int>(points[i].x) << ' '
                  << static_cast<int>(points[i].y) << ' '
                  << assignment[i] << '\n';
    }
}