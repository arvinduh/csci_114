//
//  main.cpp
//  programming exam task 3
//
//  Created by Andrew Goodney on 11/18/25.
//

#include <matplot/matplot.h>

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

typedef std::unordered_map<std::string, std::unordered_map<std::string, int>>
    BugFrequencyType;

// Header names for insect orders (excluding "Total")
const std::vector<std::string> INSECT_HEADERS = {
    "Diptera",    "Hymenoptera", "Hemiptera",  "Psocoptera", "Coleoptera",
    "Collembola", "Arachnid",    "Thysanura",  "Isoptera",   "Lepidoptera",
    "Neuroptera", "Larave",      "Orthoptera", "Unident",    "Other Orders"};

std::vector<std::string> split(const std::string& str, char delimiter) {
  size_t start = 0;
  size_t end = str.find(delimiter);
  std::vector<std::string> tokens;

  while (end != std::string::npos) {
    tokens.push_back(str.substr(start, end - start));
    start = end + 1;
    end = str.find(delimiter, start);
  }
  tokens.push_back(str.substr(start));
  return tokens;
}

BugFrequencyType get_frequencies(const std::string& filename) {
  BugFrequencyType frequencies;
  std::ifstream file(filename);

  if (!file.is_open()) {
    std::cerr << "Error opening file: " << filename << std::endl;
    return frequencies;
  }

  std::string line;

  // Skip header line
  std::getline(file, line);

  // Read each line from the file
  while (std::getline(file, line)) {
    std::vector<std::string> tokens = split(line, ',');

    // Check if we have enough data in the column
    if (tokens.size() < 33) {
      std::cerr << "Warning: skipping line with insufficient columns"
                << std::endl;
      continue;
    }

    std::string light_type = tokens[0];

    // Get frequencies for each insect order
    for (size_t i = 0; i < 14; ++i) {
      frequencies[INSECT_HEADERS[i]][light_type] += std::stoi(tokens[i + 17]);
    }

    // IGNORE "Other Orders" from column 32
    // frequencies[INSECT_HEADERS[14]][light_type] += std::stoi(tokens[32]);
  }
  return frequencies;
}

int main(int argc, const char* argv[]) {
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [datafile.csv]" << std::endl;
    return 1;
  }

  std::string filename = (argc == 2) ? argv[1] : "bug-attraction.csv";
  BugFrequencyType frequencies = get_frequencies(filename);

  if (frequencies.empty()) {
    std::cerr << "No data loaded. Exiting." << std::endl;
    return 1;
  }

  // Find the total number of each species
  std::unordered_map<std::string, int> total_per_insect;

  for (const std::string& insect_order : INSECT_HEADERS) {
    const std::unordered_map<std::string, int>& light_frequencies =
        frequencies[insect_order];

    int total = 0;
    for (const auto& [_, frequency] : light_frequencies) {
      total += frequency;
    }
    total_per_insect[insect_order] = total;
  }

  // Sort and get the top 4 insect orders
  // Convert map to vector of pairs for sorting
  std::vector<std::pair<std::string, int>> sorted_insects(
      total_per_insect.begin(), total_per_insect.end());

  // Sort in descending order based on frequency
  std::sort(sorted_insects.begin(), sorted_insects.end(),
            [](const auto& a, const auto& b) { return a.second > b.second; });

  // Resize to keep only top 4
  sorted_insects.resize(4);

  std::vector<std::string> light_types;
  for (const auto& [light_type, _] : frequencies[INSECT_HEADERS[0]]) {
    light_types.push_back(light_type);
  }
  // Sort light types for consistent ordering
  std::sort(light_types.begin(), light_types.end());

  matplot::figure();
  std::vector<std::vector<double>> Y;

  // Build data in normal order (largest to smallest)
  for (const auto& [insect_order, _] : sorted_insects) {
    std::vector<double> y_values;
    for (const std::string& light : light_types) {
      y_values.push_back(frequencies[insect_order][light]);
    }
    Y.push_back(std::move(y_values));
  }

  // Build legend in reverse order so it matches the visual stacking
  std::vector<std::string> legend_labels;
  for (auto it = sorted_insects.rbegin(); it != sorted_insects.rend(); ++it) {
    legend_labels.push_back(it->first);
  }

  matplot::barstacked(Y);
  matplot::legend(legend_labels);

  matplot::xlabel("Light Type");
  matplot::ylabel("Number of Insects Attracted");
  matplot::title("Insect Attraction by Light Type (Top 4 Insect Orders)");

  // Set X-tick labels (from matplot documentation)
  matplot::gca()->x_axis().ticklabels(light_types);
  matplot::show();

  return 0;
}
