#include <iostream>
#include <string>

#include "./ParserEngine/parser.h"
#include "./KMeans/kmeans.h"

int main(int argc, char* argv[]){
    if(argc != 3){
        std::cerr << "Usage: "<< argv[0] << " k <filename>\n";
        return 1;
    }

    int in_k = 0;
    try{
        in_k = std::stoi(argv[1]);
    }
    catch (const std::exception& e) {
        std::cerr << "Error: Invalid k value (" << e.what() << ")\n";
        return 1; 
    }

    std::vector<Point> input_points = Parser::parseFile(argv[2]);
    KMeans obj(in_k);
    obj.fit(input_points);

    std::vector<$32> assignments;
    assignments.reserve(input_points.size());

    for(const auto& p : input_points){
        assignments.push_back(obj.predict(p));
    }
    Parser::outputFile("output.txt", input_points, assignments);
}