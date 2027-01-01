/// @file
/// The TOPSIS decision making method.

#pragma once

#include "numerical/decision_problem.hpp"

#include <vector>

namespace numerical
{

/// Rates alternatives by their closeness to the ideal solution.
/// @param problem Decision to make.
/// @return Closeness of each alternative, from 0 (worst on every criterion) to 1 (best on every
///   criterion). If no criterion tells the alternatives apart, all of them get 0.5.
/// @throws std::invalid_argument If the problem is invalid.
std::vector<double> topsis(const DecisionProblem& problem);

} // namespace numerical
