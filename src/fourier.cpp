#include "numerical/fourier.hpp"

#include <cmath>
#include <functional>
#include <stdexcept>
#include <vector>

namespace numerical
{
namespace
{

constexpr double pi = 3.14159265358979323846;

double integrate(const std::function<double(double)>& f, double lower, double upper, int intervals)
{
    const double step = (upper - lower) / intervals;
    double sum = (f(lower) + f(upper)) / 2;
    for (int i = 1; i < intervals; ++i)
    {
        sum += f(lower + i * step);
    }
    return sum * step;
}

void require_harmonic_count(int harmonic_count)
{
    if (harmonic_count < 0)
    {
        throw std::invalid_argument("the number of harmonics must not be negative");
    }
}

} // namespace

FourierSeries fourier_series(const std::function<double(double)>& f, double lower, double upper,
                             int harmonic_count, int intervals)
{
    require_harmonic_count(harmonic_count);
    const double period = upper - lower;
    if (!(period > 0) || !std::isfinite(period))
    {
        throw std::invalid_argument("the interval must be finite and end after it starts");
    }
    if (intervals <= 0)
    {
        throw std::invalid_argument("the number of intervals must be positive");
    }

    FourierSeries series{integrate(f, lower, upper, intervals) / period, 2 * pi / period, {}};
    for (int k = 1; k <= harmonic_count; ++k)
    {
        const double frequency = k * series.frequency;
        const double cosine = integrate([&](double x) { return f(x) * std::cos(frequency * x); },
                                        lower, upper, intervals);
        const double sine = integrate([&](double x) { return f(x) * std::sin(frequency * x); },
                                      lower, upper, intervals);
        series.harmonics.push_back({2 * cosine / period, 2 * sine / period});
    }
    return series;
}

FourierSeries harmonic_analysis(const std::vector<Sample>& samples, int harmonic_count)
{
    require_harmonic_count(harmonic_count);
    if (samples.empty())
    {
        throw std::invalid_argument("harmonic analysis needs at least one sample");
    }

    const auto count = static_cast<double>(samples.size());
    FourierSeries series{0, 1, {}};
    for (const Sample& sample : samples)
    {
        series.mean += sample.value / count;
    }
    for (int k = 1; k <= harmonic_count; ++k)
    {
        Harmonic harmonic{0, 0};
        for (const Sample& sample : samples)
        {
            const double angle = k * sample.degrees * pi / 180;
            harmonic.cosine += 2 * sample.value * std::cos(angle) / count;
            harmonic.sine += 2 * sample.value * std::sin(angle) / count;
        }
        series.harmonics.push_back(harmonic);
    }
    return series;
}

} // namespace numerical
