/// @file
/// The PROMETHEE decision making method.

#pragma once

#include "numerical/decision_problem.hpp"

#include <vector>

namespace numerical
{

/// Rates alternatives by net outranking flow, with the "usual" preference function.
///
/// Flows are divided by the number of alternatives n. Many texts divide by n - 1 instead, which
/// scales every flow but does not change the ranking.
/// @param problem Decision to make.
/// @return Net flow of each alternative, which is positive if it outranks more than it is
///   outranked. The flows add up to zero.
/// @throws std::invalid_argument If the problem is invalid.
std::vector<double> promethee(const DecisionProblem& problem);

} // namespace numerical
