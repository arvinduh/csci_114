### CSCI 114 Lab 8

In this lab you will practice with using the **dlib** machine learning library. An Xcode and Visual Studio project has been provided that includes a copy of the dlib code. You will implement a program that uses the kmeans clustering algorithm on the Iris dataset.

#### dlib

The home page for the dlib project can be found here: https://https://dlib.net/ 

dlib provides implementations of many algorithms and other functions necessary to experiment with machine learning and other types of scientific computing.

#### kmeans

The kmeans clustering algorithm is an unsupervised algorithm that finds *k* centroids in a multidimensional dataset that minimize the squared distance between the points and the closest centroid. The animation below shows the process as the dataset is partitioned into three clusters. See https://en.wikipedia.org/wiki/K-means_clustering for more information.

<img src="./img/K-means_convergence.gif" alt="K-means_convergence" style="zoom:50%;" />

#### Implementing kmeans with dlib

Dlib has several ways to perform kmeans on a dataset, however the easiest is to use the convenience function `find_clusters_using_kmeans(samples, centers)`. The function takes two arguments:

- `samples` a vector of `double` valued samples. Can be multidimensional. For example on the Iris data, each row of the input file (sepal width, sepal length, petal width, petal lenght) is turned into one 4-dimensional sample.
- `centers` a vector with the same type as the samples, however the number of items in the vector is used to set the number of clusters for k-means. For example, on the Iris data we will have three items in this vector.

In order to use this function we first need to fill in our vector of `samples` by reading the data from the input file. Then we can use `pick_initial_clusters(3, centers, samples)`, which will use the samples to estimate *k* (here 3) guesses for the centroids. Then we can call `find_clusters_using_kmeans()`.

`find_clusers_using_kmeans()` will set the values of the *k* items in `centers` to the centroids.

#### Your task

Starting with the skeleton code provided you will analyze the Iris dataset using kmeans. A version of the Iris dataset has been provided that is tab separated vs. comma separated, making it eaiser to parse using the extraction (`>>`) operator. The skeleton already reads in and ignores the header line.

Follow the following steps to finish the program:

- Write a `for` loop that iterates over the lines of the file. This loop will fill in the `samples` vector
  - Read in the sepal length (`sl`), sepal width (`sw`), petal length (`pl`) and petal width (`pw`) and the species name.
  - Create a variable `sample` of type `sample_type`
  - Set `sample(0) = sl`, `sample(1) = sw`, `sample(2) = pl` and `sample(3) = pw`
  - Push `sample` into the vector `samples`
- Call `pick_initial_centers(3, centers, samples)`
- Call `find_clusters_using_kmeans(samples, centers)`

After calling `find_clusters_using_kmeans()` the `centers` vector will have the three centers (aka *centroids*) found by the algorithm. Now we need to check to see how well this algorithm has seperated our three classes.

For every sample in `samples` vector, calculate which of the three centroids is closest. Dlib provides a function `nearest_center(centers, sample)` that will give you the index of the nearest center. This is the cluster to which the sample has been assigned. Calculate for each species, how accurate the clustering was. With the way the data is sorted in the input file, the first 50 samples should be in one cluster together, the second 50 in a different cluster together and the third 50 in the final cluster. From my experimentation, the algorithm seems to assign the first 50 to cluster 0, the second to cluster 2 and the third to cluster 1. However, the assignment is not 100% accurate.

For each species, print out how accurate (in %) the clustering performed.

#### A different distance measure?

In class we looked at different vector distance measures. Regular kmeans uses Euclidian distance between the data points. However dlib also offers a version that uses the angle (cosine similarity) between the vectors as the distance metric.

- Normalize the length of each sample: instead of calling `samples.push_back(sample)`, do `samples.push_back(normalize(sample))`
- Change the call in your code from `find_clusters_using_kmeans()` to `find_clusters_using_angular_kmeans()`

How did the clustering accuracy change? 

To be thorough, update your program to run the following experiments (you only need to read the samples once, but you might want to make a second samples vector (`normalized_samples`) with the normalized samples:

- kmeans with raw samples
- kmeans with normalized samples
- Angular kmeans with normalized samples

Which one is best with this dataset?



