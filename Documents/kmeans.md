The aim of the kmeans algorithm is to cluster points into k groups. It uses an iterative process called Expectation-Maximization (EM). The flow is as follows:
1. Initializaation: Pick K random points in the data spcae to be the initial centroid
2. Assignment: For every point, compute the distance of the point to the centroid then group them to the closest one.
3. Update: The position of the centroid is updated to be the mean of all the points assigned to it.
4. Repeat: Steps 2,3 are repeated until centroids stop moving or a defined iteration limit is hit.

The class object will follow a "clean room" seperation; the object contains variables updated through its processing, denoted by a '_' at the end of the variable name. Objects defined by a user would be absent of the underscore.

There are three user functions exposed, the initilzation, which is where parameters are set, the fit(), which is where the data is ran, and predict() which just returns a cluster that is closest to the point. so in a real situation, you would use this function to predict the closest point.

So basically just three primary functions, setup, work, and results.