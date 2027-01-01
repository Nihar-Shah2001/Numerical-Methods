#include "numerical/shear_stress_model.hpp"

#include <cmath>
#include <istream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace numerical
{
namespace
{

// Empirical constants of the model.
constexpr double a1 = 5678.83;
constexpr double a2 = 0.212;
// Permeability of free space, in H/m.
constexpr double mu0 = 1.257e-06;

} // namespace

double predict_shear_stress(const Parameters& parameters, const Measurement& measurement)
{
    const auto& [b, c, d, e, f] = parameters;
    const double ratio =
        measurement.field /
        (a1 * std::pow(measurement.volume_fraction * measurement.magnetization, a2));
    const double power = std::pow(ratio, b);
    return power / (power + 1) * c * std::pow(measurement.volume_fraction, d) * mu0 *
           std::pow(measurement.magnetization, e) * std::pow(measurement.field, f);
}

double total_absolute_error(const Parameters& parameters,
                            const std::vector<Measurement>& measurements)
{
    double error = 0;
    for (const Measurement& measurement : measurements)
    {
        error += std::abs(measurement.shear_stress - predict_shear_stress(parameters, measurement));
    }
    return std::isnan(error) ? std::numeric_limits<double>::infinity() : error;
}

std::vector<Measurement> read_measurements(std::istream& input, int count)
{
    std::vector<Measurement> measurements;
    for (int i = 0; i < count; ++i)
    {
        Measurement row{};
        if (!(input >> row.volume_fraction >> row.field >> row.shear_stress >> row.magnetization))
        {
            throw std::runtime_error("expected " + std::to_string(count) +
                                     " rows of four numbers, but row " + std::to_string(i + 1) +
                                     " is missing or incomplete");
        }
        measurements.push_back(row);
    }
    return measurements;
}

void require_valid_fit_input(const std::vector<Measurement>& measurements,
                             const ParameterBounds& bounds)
{
    if (measurements.empty())
    {
        throw std::invalid_argument("fitting needs at least one measurement");
    }
    for (const Bounds& range : bounds)
    {
        if (!std::isfinite(range.lower) || !std::isfinite(range.upper) || range.lower > range.upper)
        {
            throw std::invalid_argument("each lower bound must be at most its upper bound");
        }
    }
}

} // namespace numerical
