//
//  main.cpp
//  lab7
//
//  Created by Andrew Goodney on 3/26/25.
//

#include <fstream>
#include <iostream>
#include <numeric>
#include <string_view>
#include <vector>

/// @brief Splits a row into two parts based on the first comma delimiter.
/// @param row The row of text to split.
/// @return A pair containing the two parts of the row.
std::pair<double, int> splitRow(std::string_view row) {
  size_t pos = row.find(',');
  return {std::stod(std::string(row.substr(0, pos))),
          std::stoi(std::string(row.substr(pos + 1)))};
}

/// @brief Computes the mean of a vector of numeric types.
/// @tparam T The numeric type of the vector elements.
/// @param data The vector of numeric types.
/// @return The mean of the vector elements.
template <typename T>
double computeMean(const std::vector<T>& data) {
  static_assert(std::is_arithmetic<T>::value,
                "computeMean requires a vector of numeric types.");
  if (data.empty()) {
    return 0;
  }
  return std::reduce(data.begin(), data.end(), 0.0) / data.size();
}

int main(int argc, const char* argv[]) {
  // Check for correct number of command-line arguments
  if (argc > 2 || argc < 1) {
    std::cerr << "Usage: " << argv[0] << " [data_file_path]\n";
    return 1;
  }

  // Assume default file path if none provided
  std::string path = (argc == 2) ? argv[1] : "gpa_sat.csv";

  // Vectors to hold GPA and SAT scores
  std::vector<double> gpas(100);
  std::vector<int> sats(100);
  std::ifstream file(path);

  // Read data from CSV file
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << path << "\n";
    return 1;
  }

  std::string line;
  std::getline(file, line);  // Skip header line
  while (std::getline(file, line)) {
    std::pair<double, int> row = splitRow(line);
    gpas.push_back(row.first);
    sats.push_back(row.second);
  }

  // Compute means
  double gpa_mean = computeMean(gpas);
  double sat_mean = computeMean(sats);

  // Calculate best fit line parameters
  double numerator = 0, denominator = 0;
  double delta_gpa, delta_sat;

  for (size_t i = 0; i < gpas.size(); ++i) {
    delta_gpa = gpas[i] - gpa_mean;
    delta_sat = sats[i] - sat_mean;
    numerator += delta_gpa * delta_sat;
    denominator += delta_gpa * delta_gpa;
  }

  double beta = numerator / denominator;
  double alpha = sat_mean - beta * gpa_mean;

  // Calculate R-squared
  double ss_total = 0, ss_residual = 0, sat_predicted, delta;
  for (size_t i = 0; i < gpas.size(); ++i) {
    sat_predicted = alpha + beta * gpas[i];
    delta = sats[i] - sat_predicted;
    ss_total += (sats[i] - sat_mean) * (sats[i] - sat_mean);
    ss_residual += delta * delta;
  }

  double r_squared = 1 - (ss_residual / ss_total);

  // Output results
  std::cout << "Lin Reg: SAT score = " << alpha << " + " << beta << "*GPA\n";
  std::cout << "R-squared: " << r_squared << "\n";

  return 0;
}
