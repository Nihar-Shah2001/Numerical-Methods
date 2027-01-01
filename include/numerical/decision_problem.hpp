/// @file
/// Input shared by the multi-criteria decision making methods.

#pragma once

#include <cstddef>
#include <cstdint>
#include <istream>
#include <vector>

namespace numerical
{

/// Which values of a criterion are good.
enum class Direction : std::uint8_t
{
    lower_is_better,  ///< A cost.
    higher_is_better, ///< A benefit.
};

/// One criterion and how every alternative scores on it.
struct Criterion
{
    Direction direction;        ///< Which scores are good.
    double weight;              ///< Importance relative to the other criteria.
    std::vector<double> scores; ///< Score of each alternative.
};

/// A choice between alternatives: one entry per criterion, each scoring the same alternatives.
using DecisionProblem = std::vector<Criterion>;

/// Checks that a decision problem can be solved.
/// @param problem Problem to check.
/// @throws std::invalid_argument If there are no criteria or alternatives, the criteria score
///   different numbers of alternatives, a number is not finite, or a weight is negative.
void require_valid(const DecisionProblem& problem);

/// Reads a decision problem from its three files.
/// @param scores One row per criterion, with one value per alternative.
/// @param directions One value per criterion: 1 if higher is better, 0 if lower is better.
/// @param weights One weight per criterion.
/// @param criteria Number of criteria.
/// @param alternatives Number of alternatives.
/// @return The problem.
/// @throws std::runtime_error If a value is missing or a direction is neither 0 nor 1.
DecisionProblem read_decision_problem(std::istream& scores, std::istream& directions,
                                      std::istream& weights, int criteria, int alternatives);

/// Finds the alternative with the highest rating.
/// @param ratings Rating of each alternative, at least one.
/// @return Index of the best alternative, counted from 0. The first one wins a tie.
/// @throws std::invalid_argument If @p ratings is empty.
std::size_t best_alternative(const std::vector<double>& ratings);

} // namespace numerical
