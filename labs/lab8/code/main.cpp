//
//  main.cpp
//  lab8
//
//  Created by Andrew Goodney on 4/2/25.
//

#include <dlib/clustering.h>
#include <dlib/rand.h>

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

typedef dlib::matrix<double, 4, 1> sample_type;

std::vector<sample_type> readFile(const std::string& file_name,
                                  bool normalized = false) {
  std::vector<sample_type> samples;

  std::ifstream ifile(file_name);
  if (!ifile.is_open()) {
    std::cerr << "Error: Could not open file " << file_name << std::endl;
    return samples;
  }

  std::string line;
  getline(ifile, line);

  // Read the data
  double sl, sw, pl, pw;
  std::string species;

  while (ifile >> sl >> sw >> pl >> pw >> species) {
    sample_type sample({sl, sw, pl, pw});
    if (normalized) {
      sample = dlib::normalize(sample);
    }
    samples.push_back(sample);
  }

  ifile.close();
  return samples;
}

double accuracy(const std::vector<sample_type>& samples,
                const std::vector<sample_type>& centers) {
  if (samples.empty() || centers.empty()) {
    return 0.0;
  }

  // Vector of counts where counts[i][j] is the number of samples from
  // group i assigned to cluster j
  std::vector<std::vector<int>> counts(centers.size(),
                                       std::vector<int>(centers.size(), 0));

  int splits = samples.size() / centers.size();
  for (int i = 0; i < samples.size(); ++i) {
    counts[i / splits]
          [static_cast<int>(dlib::nearest_center(centers, samples[i]))]++;
  }

  // Everything past this point is probably black magic
  // (I have no clue whats going on)
  std::vector<std::tuple<int, int, int>> mapping;
  for (int i = 0; i < centers.size(); ++i) {
    for (int j = 0; j < centers.size(); ++j) {
      mapping.push_back(std::make_tuple(counts[i][j], i, j));
    }
  }

  // Basically get a vector of (count, group, cluster) tuples sorted by count
  // descending The biggest match between a group and cluster will be first
  std::sort(mapping.rbegin(), mapping.rend(), [](const auto& a, const auto& b) {
    return std::get<0>(a) < std::get<0>(b);
  });

  // Now pick the best non-conflicting matches
  std::vector<std::pair<int, int>> cluster_assignments;

  // While there are still mappings to process
  while (!mapping.empty()) {
    auto [count, group, cluster] = mapping.front();
    cluster_assignments.push_back(std::make_pair(group, cluster));

    // Remove all mappings with this group or cluster
    mapping.erase(std::remove_if(mapping.begin(), mapping.end(),
                                 [group, cluster](const auto& tup) {
                                   return std::get<1>(tup) == group ||
                                          std::get<2>(tup) == cluster;
                                 }),
                  mapping.end());
  }

  // Now compute the accuracy based on these assignments
  int correct = 0;
  for (const auto& [group, cluster] : cluster_assignments) {
    correct += counts[group][cluster];
  }

  return static_cast<double>(correct) / samples.size();
}

void runExperiment(const std::vector<sample_type>& samples,
                   const std::string& description, bool angular = false,
                   int num_clusters = 3) {
  // KMeans
  std::vector<sample_type> centers;
  dlib::pick_initial_centers(num_clusters, centers, samples);

  // Angular or not
  if (angular) {
    dlib::find_clusters_using_angular_kmeans(samples, centers);
  } else {
    dlib::find_clusters_using_kmeans(samples, centers);
  }

  double acc = accuracy(samples, centers);
  std::cout << description << ": " << acc << '\n';
}

int main(int argc, const char* argv[]) {
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [file_name]" << std::endl;
    return 1;
  }

  std::string fileName = argc == 2 ? argv[1] : "iris.tsv";

  // Less efficient than reading once, but good enough for this lab
  std::vector<sample_type> samples = readFile(fileName);
  std::vector<sample_type> normalized = readFile(fileName, true);

  // Run all three experiments
  runExperiment(samples, "K-means with raw samples", false);
  runExperiment(normalized, "K-means with normalized samples", false);
  runExperiment(normalized, "Angular K-means with normalized samples", true);

  return 0;
}
