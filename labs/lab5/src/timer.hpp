#pragma once
#include <chrono>
#include <iostream>
#include <string>

namespace lab5 {

/**
 * @brief Measures and reports runtime of an operation across multiple
 * iterations with increasing input sizes.
 *
 * @tparam SetupFunc Type of the setup function.
 *                   Callable signature: (int iteration_number) -> void
 * @tparam OperationFunc Type of the operation function.
 *                       Callable signature: (int iteration_number) -> void
 * @tparam SizeFunc Type of the size getter function.
 *                  Callable signature: () -> size_t
 *
 * @param iterations Number of iterations to run.
 * @param setup Function to set up the data structure for each iteration.
 * @param operation Function containing the operation to time.
 * @param get_size Function to get the current size for reporting.
 * @param out The ostream to write CSV output to. Defaults to std::cout.
 *
 * @note Writes a CSV-formatted report to the provided 'out' stream.
 *       Columns: size, duration_sec
 */
template <typename SetupFunc, typename OperationFunc, typename SizeFunc>
void measureRuntime(int iterations, SetupFunc setup, OperationFunc operation,
                    SizeFunc get_size, std::ostream& out = std::cout) {
  // Print the CSV header row
  out << "size,duration_sec\n";

  for (int i = 1; i < iterations + 1; ++i) {
    // Run setup (not timed)
    setup(i);

    // Get size before operation
    size_t size = get_size();

    // Time the operation
    const auto start = std::chrono::steady_clock::now();
    operation(i);
    const auto end = std::chrono::steady_clock::now();
    const std::chrono::duration<double> diff = end - start;

    // Report results as a CSV row
    out << size << "," << diff.count() << "\n";
  }
}

}  // namespace lab5