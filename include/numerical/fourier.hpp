/// @file
/// Fourier series of functions and of tabulated data.

#pragma once

#include <functional>
#include <vector>

namespace numerical
{

/// Coefficients of one harmonic.
struct Harmonic
{
    double cosine; ///< Coefficient of the cosine.
    double sine;   ///< Coefficient of the sine.
};

/// A truncated Fourier series.
///
/// Its value at x is mean + sum of (cosine * cos(k * frequency * x) + sine * sin(k * frequency *
/// x)), where k counts the harmonics from 1.
struct FourierSeries
{
    double mean;                     ///< Constant term, the mean of the function.
    double frequency;                ///< Angular frequency of the first harmonic.
    std::vector<Harmonic> harmonics; ///< Coefficients, starting with the first harmonic.
};

/// One point of a tabulated function.
struct Sample
{
    double degrees; ///< Position in degrees.
    double value;   ///< Value at that position.
};

/// Number of trapezoids used for each integral unless the caller chooses otherwise.
inline constexpr int default_intervals = 1'000'000;

/// Computes the Fourier series of a function on an interval, by the trapezoidal rule.
/// @param f Function to expand. It is treated as periodic with period @p upper - @p lower.
/// @param lower Start of the interval.
/// @param upper End of the interval.
/// @param harmonic_count Number of harmonics, which may be 0.
/// @param intervals Number of trapezoids for each integral.
/// @return The series.
/// @throws std::invalid_argument If the interval is empty or not finite, @p harmonic_count is
///   negative, or @p intervals is not positive.
FourierSeries fourier_series(const std::function<double(double)>& f, double lower, double upper,
                             int harmonic_count, int intervals = default_intervals);

/// Computes the Fourier series of tabulated data by harmonic analysis.
/// @param samples Points spaced evenly over 360 degrees, without repeating the end point.
/// @param harmonic_count Number of harmonics, which may be 0.
/// @return The series, whose variable is in radians.
/// @throws std::invalid_argument If there are no samples or @p harmonic_count is negative.
FourierSeries harmonic_analysis(const std::vector<Sample>& samples, int harmonic_count);

} // namespace numerical
