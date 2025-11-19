//
//  main.cpp
//  programming exam task 1
//
//  Created by Andrew Goodney on 11/18/25.
//

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>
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

    // Add "Other Orders" from column 32
    frequencies[INSECT_HEADERS[14]][light_type] += std::stoi(tokens[32]);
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

  std::cout << "Frequencies of categories per insect type:" << std::endl;
  std::cout << std::right << std::setw(15) << "Insect Order" << std::right
            << std::setw(20) << "Favorite Light Type" << std::right
            << std::setw(15) << "Frequency" << '\n';

  // For each insect order, find which light type has the highest frequency
  for (const std::string& insect_order : INSECT_HEADERS) {
    const std::unordered_map<std::string, int>& light_frequencies =
        frequencies[insect_order];

    std::string favorite_light = "";
    int max_frequency = 0;

    // Find the light type with the maximum frequency for this insect order
    for (const auto& [light_type, frequency] : light_frequencies) {
      if (frequency > max_frequency) {
        max_frequency = frequency;
        favorite_light = light_type;
      }
    }

    std::cout << std::right << std::setw(15) << insect_order << std::right
              << std::setw(20) << favorite_light << std::right << std::setw(15)
              << max_frequency << '\n';
  }

  return 0;
}