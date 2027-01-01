#include "numerical/promethee.hpp"
#include "numerical/decision_problem.hpp"

#include <cstddef>
#include <vector>

namespace numerical
{

std::vector<double> promethee(const DecisionProblem& problem)
{
    require_valid(problem);
    const std::size_t alternatives = problem.front().scores.size();
    std::vector<double> flows(alternatives);
    for (const Criterion& criterion : problem)
    {
        const double share = criterion.weight / static_cast<double>(alternatives);
        for (std::size_t i = 0; i < alternatives; ++i)
        {
            for (std::size_t j = 0; j < alternatives; ++j)
            {
                const bool higher = criterion.scores[i] > criterion.scores[j];
                const bool lower = criterion.scores[i] < criterion.scores[j];
                if (criterion.direction == Direction::higher_is_better ? higher : lower)
                {
                    flows[i] += share;
                    flows[j] -= share;
                }
            }
        }
    }
    return flows;
}

} // namespace numerical
