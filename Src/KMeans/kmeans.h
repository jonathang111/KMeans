#pragma once
#include <algorithm>
#include <vector>
#include <limits>
#include <random>

#include "../Helpers/Types.h"
#include "../Helpers/Point.h"

class KMeans{
    public:
        struct IterationData{
            $32 iterationIndex;
            $64_f totalIntertia;
            std::vector<Point> tempCentroids;
            $64_f movementDelta;
        };

        KMeans($32 in_k = 3, $32 in_max_iter = 300, $64_f in_tolerance = 1e-4) 
            : k([&]{
                  $32 lo = 2, hi = 100;
                  if (in_k < lo) return lo;
                  if (in_k > hi) return hi;
                  return in_k;
              }()),
              max_iter([&]{
                  $32 lo = 2, hi = 1000;
                  if (in_max_iter < lo) return lo;
                  if (in_max_iter > hi) return hi;
                  return in_max_iter;
              }()),
              tolerance([&]{
                  $64_f lo = 1e-4, hi = 1.0;
                  if (in_tolerance < lo) return lo;
                  if (in_tolerance > hi) return hi;
                  return in_tolerance;
              }()){}
        
        void fit(std::vector<Point>&); //run model to compute centroids
        $32 predict(Point); //find closest centroid

    private:
        $32 k = 0;
        $32 max_iter;
        $64_f tolerance;

        $32 n_iter_ = 0;
        Bool converged_ = False;

        std::vector<Point> centroids_;
        std::vector<IterationData> history_;
};