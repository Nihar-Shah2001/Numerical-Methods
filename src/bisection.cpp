#include "numerical/bisection.hpp"

#include <cmath>
#include <functional>
#include <stdexcept>
#include <utility>

namespace numerical
{
namespace
{

double middle(double lower, double upper)
{
    return lower + (upper - lower) / 2;
}

} // namespace

bool brackets_root(const std::function<double(double)>& f, double lower, double upper)
{
    // Compare signs instead of multiplying, because a product of tiny values underflows to zero.
    const double at_lower = f(lower);
    const double at_upper = f(upper);
    return at_lower == 0 || at_upper == 0 || (at_lower < 0 && at_upper > 0) ||
           (at_lower > 0 && at_upper < 0);
}

BisectionResult bisect(const std::function<double(double)>& f, double lower, double upper,
                       double tolerance)
{
    if (!(tolerance > 0))
    {
        throw std::invalid_argument("the tolerance must be positive");
    }
    if (!std::isfinite(lower) || !std::isfinite(upper))
    {
        throw std::invalid_argument("the interval must be finite");
    }
    if (!brackets_root(f, lower, upper))
    {
        throw std::invalid_argument("the function must change sign over the interval");
    }
    if (lower > upper)
    {
        std::swap(lower, upper);
    }
    if (f(lower) == 0)
    {
        return {lower, {}};
    }
    if (f(upper) == 0)
    {
        return {upper, {}};
    }

    const bool rising = f(upper) > 0;
    BisectionResult result{middle(lower, upper), {}};
    while (true)
    {
        const double midpoint = result.root;
        const double value = f(midpoint);
        if (std::isnan(value))
        {
            throw std::runtime_error("the function is not a number inside the interval");
        }
        result.steps.push_back({lower, upper, midpoint, value});
        if (value == 0)
        {
            return result;
        }
        if ((value > 0) == rising)
        {
            upper = midpoint;
        }
        else
        {
            lower = midpoint;
        }
        result.root = middle(lower, upper);
        // The second test ends the loop when no number lies between the ends.
        if (std::abs(result.root - midpoint) < tolerance || result.root == lower ||
            result.root == upper)
        {
            return result;
        }
    }
}

} // namespace numerical
