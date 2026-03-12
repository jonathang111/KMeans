The fit function included in the KMeans class is a function that runs the model to compute the centroids. It uses private variables included in the KMeans class, including parameters defined in initialization, such as tolerence, iteration max, and centroid count.

The fit algorithm can be broken up into distinct steps; first is the initilization portion. The function first ensures that there is enough points in the provided data set so that you can actually have k centroids, else it just returns.
    - Possibly will make it return flase for main exec safety

Private list centroids are cleared and revserved with k sized vector. Following this, initial centroids are randomly chosen, this is done by creating a index vector of type size_t (which is just an unsigned int), then you populate it with the number of elements in the provided data input vector<Point>. A mt19937 random num enginer is created by being seeded with a random_device. The shuffle funciton is then used to shuffle the vector of indices, then the first k indices are used as the starting centroids. Thus creating truly random (as far as computers can call random) initial centroids.

Before entering the main processing loop, an assignemnt vector is made of size in_data, each index in the assignment vector corresponds to a point in the in_data vector, but each element held at the index represents the cluster it was assigned to.

The main loop runs until the current iterations his the max_iter defined in the initilization of the object. To actually compute the cluster assignment, a simple algorithm runs through each point, then for each point:
    create a bestDist set to max of os
    let bext index be 0
    compute distance from point to each centroid
        if computed distance is less thant he current best distance, replace best dist with computed dist
    end by assignmnet[i] = bestIdx

This loop leverages the eucledian distance funct defined in the Point structure.

After this, the assignment list is processed and each point has a cluster it is closest to. The intertia is computed by summing the data points' distance to their assigned cluster.

New centroids are then computed, this involves creates a new temporary list of centroids, then for each point thats assigned to it, sum the current distance and keep track of the number of points assigned to the centroids. Then just compute the new centroid by dividing summed x,y coords by the count we got ealier. There's also a check used to prevent div by 0, if the count happens to be 0, then the new centroid is just set to the old one.

The delta between the old and new centroids are computed, this uses the max of all the points rather than a sum of all changes for the centroids.

The history is updated; this history is held for diagnostic data, i'm not even sure if i'll make a funciton to expose it for this assignment.

Centroids are update with the new centroids computed earlier, this will be used for the next iteration, finally 

Then finally, for algorithmic sanity, we do a maxMove <= tolerance, this ensures that the algorithm stops after a certain point if movements are too small to make a difference. Tolerence is also user defined during initialization.

