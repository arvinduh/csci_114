//
//  iris.cpp
//  iris
//
//  Created by Andrew Goodney on 2/9/25.
//

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_map>
#include <vector>

// A lot of hard coded values. Not best practice, but "blazingly fast" LOL
// Also the dataset is standardized so should be fine.

struct Row {
  double data[4];
  std::string species;
};

struct Statistics {
  double min = std::numeric_limits<double>::max();
  double max = std::numeric_limits<double>::lowest();
  double sum = 0.0;
  int count = 0;
  double mean() const { return (count == 0) ? 0.0 : sum / count; }
};

struct Flower {
  std::vector<double> raw_data[4];
  Statistics flowerStats[4];
  double deviations[4]{0.0, 0.0, 0.0, 0.0};
};

void split(Row& row, std::string_view str, char delimiter = ',') {
  size_t start = 0;
  size_t end = str.find(delimiter);
  int fieldIndex = 0;

  while (end != std::string_view::npos) {
    std::string_view token = str.substr(start, end - start);
    if (fieldIndex < 4) {
      row.data[fieldIndex] = std::stod(std::string(token));
    } else if (fieldIndex == 4) {
      row.species = std::string(token);
    }
    start = end + 1;
    end = str.find(delimiter, start);
    ++fieldIndex;
  }

  // Handle the last field (species name) after the final delimiter
  if (start < str.length()) {
    std::string_view token = str.substr(start);
    if (fieldIndex < 4) {
      row.data[fieldIndex] = std::stod(std::string(token));
    } else if (fieldIndex == 4) {
      row.species = std::string(token);
    }
  }
}

int main(int argc, const char* argv[]) {
  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [csv_file_path]" << std::endl;
    return 1;
  }

  std::string filePath = (argc == 2) ? argv[1] : "iris.txt";
  std::ifstream file(filePath);

  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filePath << std::endl;
    return 1;
  }

  // Create map of species to Flower structs
  std::unordered_map<std::string, Flower> speciesMap = {
      {"Iris-setosa", Flower()},
      {"Iris-versicolor", Flower()},
      {"Iris-virginica", Flower()}};

  // Use same row and line for ultra speed cache LMFAO
  std::string line;
  Row row;

  while (std::getline(file, line)) {
    if (line.empty()) {
      continue;
    }

    split(row, line);

    Flower* current = &speciesMap[row.species];
    for (int i = 0; i < 4; ++i) {
      current->raw_data[i].push_back(row.data[i]);
      Statistics& stats = current->flowerStats[i];
      stats.min = std::min(stats.min, row.data[i]);
      stats.max = std::max(stats.max, row.data[i]);
      stats.sum += row.data[i];
      stats.count += 1;
    }
  }

  file.close();

  // Calculate deviations
  for (std::pair<const std::string, Flower>& pair : speciesMap) {
    for (int i = 0; i < 4; ++i) {
      double mean = pair.second.flowerStats[i].mean();
      double sumDev = 0.0;
      for (double val : pair.second.raw_data[i]) {
        sumDev += (val - mean) * (val - mean);
      }
      pair.second.deviations[i] =
          (pair.second.flowerStats[i].count > 1)
              ? std::sqrt(sumDev / (pair.second.flowerStats[i].count - 1))
              : 0.0;
    }
  }

  std::cout
      << "                                                     Iris Data\n"
         "---------------------------------------------------------------------"
         "-------------------------------------------------\n"
         "|      Species       | Sepal Length          | Sepal Width           "
         "| Petal Length          | Petal Width           |\n"
         "---------------------------------------------------------------------"
         "-------------------------------------------------\n";
  for (const std::pair<const std::string, Flower>& pair : speciesMap) {
    const Flower& flower = pair.second;
    std::cout << "| " << std::left << std::setw(19) << pair.first << "|";
    for (int i = 0; i < 4; ++i) {
      const Statistics& stats = flower.flowerStats[i];
      std::cout << std::fixed << std::setprecision(2) << stats.min << ", "
                << stats.max << ", " << std::setprecision(2) << stats.mean()
                << ", " << std::setprecision(2) << flower.deviations[i] << " |";
    }
    std::cout << "\n";
  }
  std::cout
      << "---------------------------------------------------------------------"
         "-------------------------------------------------\n";
  return 0;
}
