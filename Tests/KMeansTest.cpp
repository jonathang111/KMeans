#include <iostream>

#include "../Src/KMeans/kmeans.h"

int main() {
    // simple dataset with two clear clusters
    std::vector<Point> points{
        {0.0, 0.0}, {0.0, 1.0}, {1.0, 0.0}, {1.0, 1.0},
        {10.0, 10.0}, {10.0, 11.0}, {11.0, 10.0}, {11.0, 11.0}
    };

    KMeans km(2);
    km.fit(points);

    Point testA{0.5, 0.5};
    Point testB{10.5, 10.5};

    Point cA = km.predict(testA);
    Point cB = km.predict(testB);

    std::cout << "closest centroid to (0.5,0.5) -> " << cA.x << "," << cA.y << "\n";
    std::cout << "closest centroid to (10.5,10.5) -> " << cB.x << "," << cB.y << "\n";


    return 0;
}
