#include "numerical/decision_problem.hpp"
#include "numerical/promethee.hpp"
#include "numerical/topsis.hpp"

#include "check.hpp"

#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace numerical;

namespace
{

constexpr auto cost = Direction::lower_is_better;
constexpr auto benefit = Direction::higher_is_better;

DecisionProblem read(const std::string& scores, const std::string& directions,
                     const std::string& weights)
{
    std::istringstream score_text(scores);
    std::istringstream direction_text(directions);
    std::istringstream weight_text(weights);
    return read_decision_problem(score_text, direction_text, weight_text, 2, 2);
}

void rates_with_topsis()
{
    // The first alternative is best on both criteria.
    const auto clear = topsis({{cost, 0.5, {1, 2}}, {benefit, 0.5, {9, 3}}});
    CHECK(clear[0] == 1 && clear[1] == 0);
    // Each alternative wins one of two mirrored criteria, and the heavier one decides 3 to 1.
    const auto split = topsis({{benefit, 3, {1, 2}}, {benefit, 1, {2, 1}}});
    CHECK(check::close(split[0], 0.25, 1e-12) && check::close(split[1], 0.75, 1e-12));
    const auto tied = topsis({{benefit, 1, {0, 0}}, {cost, 1, {4, 4}}});
    CHECK(tied[0] == 0.5 && tied[1] == 0.5);
}

void rates_with_promethee()
{
    const auto flows = promethee({{cost, 0.6, {1, 2, 2}}, {benefit, 0.4, {5, 9, 7}}});
    CHECK(check::close(flows[0], (1.2 - 0.8) / 3, 1e-12));
    CHECK(check::close(flows[1], (0.8 - 0.6) / 3, 1e-12));
    CHECK(check::close(flows[2], (0.4 - 0.4 - 0.6) / 3, 1e-12));
    CHECK(check::close(flows[0] + flows[1] + flows[2], 0, 1e-12));
}

void reads_problems()
{
    const auto problem = read("1 2\n3 4", "0\n1", "0.3\n0.7");
    CHECK(problem.size() == 2);
    CHECK(problem[0].direction == cost && problem[1].direction == benefit);
    CHECK(problem[1].weight == 0.7 && problem[1].scores[0] == 3);
    CHECK(check::throws<std::runtime_error>([] { read("1 2 3", "0 1", "1 1"); }));
    CHECK(check::throws<std::runtime_error>([] { read("1 2 3 4", "0", "1 1"); }));
    CHECK(check::throws<std::runtime_error>([] { read("1 2 3 4", "0 2", "1 1"); }));
    CHECK(check::throws<std::runtime_error>([] { read("1 2 3 4", "0 1", "1 x"); }));
}

void rejects_invalid_problems()
{
    const double nan = std::numeric_limits<double>::quiet_NaN();
    for (const DecisionProblem& problem : {
             DecisionProblem{},
             DecisionProblem{{cost, 1, {}}},
             DecisionProblem{{cost, 1, {1, 2}}, {cost, 1, {1}}},
             DecisionProblem{{cost, -1, {1}}},
             DecisionProblem{{cost, 1, {nan}}},
         })
    {
        CHECK(check::throws<std::invalid_argument>([&] { topsis(problem); }));
        CHECK(check::throws<std::invalid_argument>([&] { promethee(problem); }));
    }
}

void picks_the_best()
{
    CHECK(best_alternative({1, 3, 2, 3}) == 1);
    CHECK(check::throws<std::invalid_argument>([] { best_alternative({}); }));
}

} // namespace

int main()
{
    rates_with_topsis();
    rates_with_promethee();
    reads_problems();
    rejects_invalid_problems();
    picks_the_best();
    return check::failures() == 0 ? 0 : 1;
}
