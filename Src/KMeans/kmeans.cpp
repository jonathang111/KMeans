#include "./kmeans.h"

void KMeans::fit(std::vector<Point>& in_data){
    if(in_data.size() < static_cast<size_t>(k)) return;

    centroids_.clear();
    centroids_.reserve(k);

    //choose random centroids
    std::vector<size_t> indices(in_data.size());
    for(size_t i = 0; i < indices.size(); ++i){
        indices[i] = i;
    }
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(indices.begin(), indices.end(), gen);
    for($32 i = 0; i < k; ++i){
        centroids_.push_back(in_data[indices[i]]);
    }

    // reset vars (again)
    history_.clear();
    n_iter_ = 0;
    converged_ = False;

    std::vector<$32> assignments(in_data.size());

    // enter main processing loop
    for($32 iter = 0; iter < max_iter; ++iter){
        n_iter_ = iter + 1;

        // assign each point a cluster
        for(size_t i = 0; i < in_data.size(); ++i){
            double bestDist = std::numeric_limits<double>::max();
            $32 bestIdx = 0;
            for($32 c = 0; c < static_cast<$32>(centroids_.size()); ++c){
                double d = in_data[i].distanceTo(centroids_[c]);
                if (d < bestDist){
                    bestDist = d;
                    bestIdx = c;
                }
            }
            assignments[i] = bestIdx;
        }

        // compute inertia
        $64_f totalInertia = 0.0;
        for (size_t i = 0; i < in_data.size(); ++i){
            totalInertia += in_data[i].distanceTo(centroids_[assignments[i]]);
        }

        // perform update step
        std::vector<Point> newCentroids(k);
        std::vector<$32> counts(k);
        for (size_t i = 0; i < in_data.size(); ++i){
            $32 idx = assignments[i];
            newCentroids[idx].x += in_data[i].x;
            newCentroids[idx].y += in_data[i].y;
            counts[idx]++;
        }
        for ($32 c = 0; c < centroids_.size(); ++c){
            if (counts[c] > 0){
                newCentroids[c].x /= counts[c];
                newCentroids[c].y /= counts[c];
            } 
            else{
                newCentroids[c] = centroids_[c];
            }
        }

        // compute movement delta
        double maxMove = 0.0;
        for ($32 c = 0; c < static_cast<$32>(centroids_.size()); ++c){
            double d = centroids_[c].distanceTo(newCentroids[c]);
            if (d > maxMove) maxMove = d;
        }

        // record diagnostics
        IterationData snapshot;
        snapshot.iterationIndex = n_iter_;
        snapshot.totalIntertia = totalInertia;
        snapshot.tempCentroids = centroids_;
        snapshot.movementDelta = maxMove;
        history_.push_back(snapshot);

        // update centroids
        centroids_ = std::move(newCentroids);

        if (maxMove <= tolerance) {
            converged_ = True;
            break;
        }
    }
}

$32 KMeans::predict(Point in_point){
    // require that fit() has been called
    if (centroids_.empty()){
        // returning origin; caller should ensure fit was executed
        return -1;
    }

    double bestDist = std::numeric_limits<double>::max();
    size_t bestIdx = 0;
    for (size_t c = 0; c < centroids_.size(); ++c){
        double d = in_point.distanceTo(centroids_[c]);
        if (d < bestDist) {
            bestDist = d;
            bestIdx = c;
        }
    }
    return bestIdx;
}