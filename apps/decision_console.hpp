/// @file
/// Input and output shared by the decision making programs.

#pragma once

#include "console.hpp"
#include "numerical/decision_problem.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace console
{

/// Asks for the size of a decision problem and reads it from Data.txt, Quality.txt and Weights.txt.
/// @return The problem.
/// @throws std::runtime_error If the input is invalid.
inline numerical::DecisionProblem ask_decision_problem()
{
    const int criteria = ask_count("Enter the number of criteria");
    const int alternatives = ask_count("Enter the number of alternatives");
    std::ifstream scores = open_input("Data.txt");
    std::ifstream directions = open_input("Quality.txt");
    std::ifstream weights = open_input("Weights.txt");
    return numerical::read_decision_problem(scores, directions, weights, criteria, alternatives);
}

/// Prints the rating of every alternative and the best one, and writes them to Results.txt.
/// @param rating_name What the ratings measure.
/// @param ratings Rating of each alternative.
/// @throws std::runtime_error If the file cannot be written.
inline void report_ratings(const std::string& rating_name, const std::vector<double>& ratings)
{
    std::ostringstream report;
    for (std::size_t i = 0; i < ratings.size(); ++i)
    {
        report << rating_name << " of alternative " << i + 1 << ": " << ratings[i] << '\n';
    }
    report << "Best alternative: " << numerical::best_alternative(ratings) + 1 << '\n';
    std::cout << "\n\n" << report.str();
    write_file("Results.txt", report.str());
}

} // namespace console
