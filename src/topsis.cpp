#include "numerical/topsis.hpp"
#include "numerical/decision_problem.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace numerical
{

std::vector<double> topsis(const DecisionProblem& problem)
{
    require_valid(problem);
    const std::size_t alternatives = problem.front().scores.size();

    // Squared distances to the ideal and negative-ideal solutions.
    std::vector<double> to_best(alternatives);
    std::vector<double> to_worst(alternatives);
    for (const Criterion& criterion : problem)
    {
        double sum_of_squares = 0;
        for (const double score : criterion.scores)
        {
            sum_of_squares += score * score;
        }
        if (sum_of_squares == 0)
        {
            continue; // Every score is zero, so this criterion adds no distance.
        }
        const double scale = criterion.weight / std::sqrt(sum_of_squares);
        const auto [lowest, highest] =
            std::minmax_element(criterion.scores.begin(), criterion.scores.end());
        const bool higher_is_better = criterion.direction == Direction::higher_is_better;
        const double best = higher_is_better ? *highest : *lowest;
        const double worst = higher_is_better ? *lowest : *highest;
        for (std::size_t i = 0; i < alternatives; ++i)
        {
            to_best[i] += std::pow(scale * (criterion.scores[i] - best), 2);
            to_worst[i] += std::pow(scale * (criterion.scores[i] - worst), 2);
        }
    }

    std::vector<double> closeness(alternatives);
    for (std::size_t i = 0; i < alternatives; ++i)
    {
        const double best = std::sqrt(to_best[i]);
        const double worst = std::sqrt(to_worst[i]);
        closeness[i] = best + worst > 0 ? worst / (best + worst) : 0.5;
    }
    return closeness;
}

} // namespace numerical
