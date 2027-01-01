#include "numerical/decision_problem.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <istream>
#include <stdexcept>
#include <string>
#include <vector>

namespace numerical
{
namespace
{

template <typename Value> Value read_value(std::istream& input, const std::string& name)
{
    Value value{};
    if (!(input >> value))
    {
        throw std::runtime_error("a " + name + " is missing or is not a number");
    }
    return value;
}

Direction read_direction(std::istream& input)
{
    switch (read_value<int>(input, "direction"))
    {
    case 0:
        return Direction::lower_is_better;
    case 1:
        return Direction::higher_is_better;
    default:
        throw std::runtime_error("a direction must be 0 or 1");
    }
}

} // namespace

void require_valid(const DecisionProblem& problem)
{
    if (problem.empty() || problem.front().scores.empty())
    {
        throw std::invalid_argument("a decision needs at least one criterion and one alternative");
    }
    for (const Criterion& criterion : problem)
    {
        if (criterion.scores.size() != problem.front().scores.size())
        {
            throw std::invalid_argument("every criterion must score the same alternatives");
        }
        if (!std::isfinite(criterion.weight) || criterion.weight < 0)
        {
            throw std::invalid_argument("weights must be finite and not negative");
        }
        if (!std::all_of(criterion.scores.begin(), criterion.scores.end(),
                         [](double score) { return std::isfinite(score); }))
        {
            throw std::invalid_argument("scores must be finite");
        }
    }
}

DecisionProblem read_decision_problem(std::istream& scores, std::istream& directions,
                                      std::istream& weights, int criteria, int alternatives)
{
    DecisionProblem problem;
    for (int i = 0; i < criteria; ++i)
    {
        Criterion criterion{read_direction(directions), read_value<double>(weights, "weight"), {}};
        for (int j = 0; j < alternatives; ++j)
        {
            criterion.scores.push_back(read_value<double>(scores, "score"));
        }
        problem.push_back(criterion);
    }
    return problem;
}

std::size_t best_alternative(const std::vector<double>& ratings)
{
    if (ratings.empty())
    {
        throw std::invalid_argument("there are no alternatives to choose from");
    }
    const auto best = std::max_element(ratings.begin(), ratings.end());
    return static_cast<std::size_t>(best - ratings.begin());
}

} // namespace numerical
