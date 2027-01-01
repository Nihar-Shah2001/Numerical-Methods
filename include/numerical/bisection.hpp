/// @file
/// Root finding by bisection.

#pragma once

#include <functional>
#include <vector>

namespace numerical
{

/// One iteration of the bisection method.
struct BisectionStep
{
    double lower;    ///< Lower end of the interval at the start of the step.
    double upper;    ///< Upper end of the interval at the start of the step.
    double midpoint; ///< Midpoint of the interval.
    double value;    ///< Function value at the midpoint.
};

/// The root and the iterations that led to it.
struct BisectionResult
{
    double root;                      ///< Approximate root.
    std::vector<BisectionStep> steps; ///< Every iteration. Empty if an end point is a root.
};

/// Tells whether the interval is known to contain a root of a continuous function.
/// @param f Function to examine.
/// @param lower One end of the interval.
/// @param upper The other end of the interval.
/// @return True if @p f is zero at an end point or has opposite signs at the two.
bool brackets_root(const std::function<double(double)>& f, double lower, double upper);

/// Finds a root of a continuous function by repeatedly halving an interval.
/// @param f Function whose root is wanted.
/// @param lower One end of the interval.
/// @param upper The other end of the interval. The ends may be given in either order.
/// @param tolerance Stop when two successive midpoints differ by less than this.
/// @return The root and every iteration.
/// @throws std::invalid_argument If @p tolerance is not positive, an end is not finite, or the
///   interval does not bracket a root.
/// @throws std::runtime_error If @p f is not a number at a midpoint.
BisectionResult bisect(const std::function<double(double)>& f, double lower, double upper,
                       double tolerance);

} // namespace numerical
