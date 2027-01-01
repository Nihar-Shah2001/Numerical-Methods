/// @file
/// Five-parameter shear-stress model of a magnetorheological fluid, and its fit to measurements.

#pragma once

#include <array>
#include <cstddef>
#include <istream>
#include <vector>

namespace numerical
{

/// Number of fitted parameters.
inline constexpr std::size_t parameter_count = 5;

/// Names of the fitted parameters, in the order used by @ref Parameters.
inline constexpr std::array<char, parameter_count> parameter_names{'B', 'C', 'D', 'E', 'F'};

/// Values of the parameters B, C, D, E and F, in that order.
using Parameters = std::array<double, parameter_count>;

/// Range in which a parameter is searched.
struct Bounds
{
    double lower; ///< Smallest value to try.
    double upper; ///< Largest value to try.
};

/// Bounds of the parameters B, C, D, E and F, in that order.
using ParameterBounds = std::array<Bounds, parameter_count>;

/// One measured data point.
struct Measurement
{
    double volume_fraction; ///< Particle volume fraction, phi.
    double field;           ///< Magnetic field strength, H.
    double shear_stress;    ///< Measured shear stress, tau.
    double magnetization;   ///< Magnetisation of the particles, M.
};

/// Parameters found by a search, with their error.
struct Fit
{
    Parameters parameters; ///< Best parameters found.
    double error;          ///< Their total absolute error.
};

/// Evaluates the model at the conditions of a measurement.
/// @param parameters Model parameters.
/// @param measurement Conditions. The measured shear stress is not used.
/// @return Predicted shear stress.
double predict_shear_stress(const Parameters& parameters, const Measurement& measurement);

/// Sums the absolute differences between predicted and measured shear stress.
/// @param parameters Model parameters.
/// @param measurements Data to compare with.
/// @return Total absolute error, or infinity if the model is undefined for a measurement.
double total_absolute_error(const Parameters& parameters,
                            const std::vector<Measurement>& measurements);

/// Reads measurements from rows of phi, H, tau and M.
/// @param input Text to read from.
/// @param count Number of rows to read. Anything after them is ignored.
/// @return The measurements.
/// @throws std::runtime_error If there are fewer than @p count complete rows.
std::vector<Measurement> read_measurements(std::istream& input, int count);

/// Checks the input shared by every fitting method.
/// @param measurements Data to fit.
/// @param bounds Search range of each parameter.
/// @throws std::invalid_argument If there are no measurements, or a bound is not finite or is
///   above its upper bound.
void require_valid_fit_input(const std::vector<Measurement>& measurements,
                             const ParameterBounds& bounds);

} // namespace numerical
