#include "numerical/grid_search.hpp"
#include "numerical/shear_stress_model.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace numerical
{
namespace
{

// Moves to the next grid point, with the last parameter varying fastest. Returns false at the end.
bool advance(GridDivisions& position, const GridDivisions& divisions)
{
    for (std::size_t i = parameter_count; i-- > 0;)
    {
        if (position.at(i) < divisions.at(i))
        {
            ++position.at(i);
            return true;
        }
        position.at(i) = 0;
    }
    return false;
}

} // namespace

Fit grid_search(const std::vector<Measurement>& measurements, const ParameterBounds& bounds,
                const GridDivisions& divisions)
{
    require_valid_fit_input(measurements, bounds);
    if (std::any_of(divisions.begin(), divisions.end(), [](int count) { return count <= 0; }))
    {
        throw std::invalid_argument("each number of divisions must be positive");
    }

    Fit best{{}, std::numeric_limits<double>::infinity()};
    GridDivisions position{};
    for (bool more = true; more; more = advance(position, divisions))
    {
        Parameters candidate{};
        for (std::size_t i = 0; i < parameter_count; ++i)
        {
            const Bounds& range = bounds.at(i);
            candidate.at(i) =
                range.lower + (range.upper - range.lower) * position.at(i) / divisions.at(i);
        }
        const double error = total_absolute_error(candidate, measurements);
        if (error < best.error)
        {
            best = {candidate, error};
        }
    }

    if (std::isinf(best.error))
    {
        throw std::runtime_error("the model is undefined at every grid point");
    }
    return best;
}

} // namespace numerical
