#include "numerical/fourier.hpp"

#include "check.hpp"

#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

using numerical::fourier_series;
using numerical::harmonic_analysis;

namespace
{

constexpr double pi = 3.14159265358979323846;

void expands_a_rectified_sine()
{
    const auto series = fourier_series([](double x) { return std::abs(std::sin(x)); }, 0, pi, 3);
    CHECK(check::close(series.mean, 2 / pi, 1e-9));
    CHECK(check::close(series.frequency, 2, 1e-12));
    CHECK(series.harmonics.size() == 3);
    for (std::size_t i = 0; i < series.harmonics.size(); ++i)
    {
        const auto k = static_cast<double>(i + 1);
        CHECK(check::close(series.harmonics[i].cosine, -4 / (pi * (4 * k * k - 1)), 1e-9));
        CHECK(check::close(series.harmonics[i].sine, 0, 1e-9));
    }
}

void expands_a_sawtooth_on_a_shifted_interval()
{
    // x on [-1, 1] is the sum of 2 (-1)^(k + 1) / (k pi) sin(k pi x).
    const auto series = fourier_series([](double x) { return x; }, -1, 1, 2);
    CHECK(check::close(series.mean, 0, 1e-9));
    CHECK(check::close(series.harmonics[0].sine, 2 / pi, 1e-9));
    CHECK(check::close(series.harmonics[1].sine, -1 / pi, 1e-9));
    CHECK(check::close(series.harmonics[0].cosine, 0, 1e-9));
}

void rejects_bad_functions()
{
    const auto f = [](double x) { return x; };
    const double infinity = std::numeric_limits<double>::infinity();
    CHECK(check::throws<std::invalid_argument>([=] { fourier_series(f, 1, 1, 1); }));
    CHECK(check::throws<std::invalid_argument>([=] { fourier_series(f, 2, 1, 1); }));
    CHECK(check::throws<std::invalid_argument>([=] { fourier_series(f, 0, infinity, 1); }));
    CHECK(check::throws<std::invalid_argument>([=] { fourier_series(f, 0, 1, -1); }));
    CHECK(check::throws<std::invalid_argument>([=] { fourier_series(f, 0, 1, 1, 0); }));
}

void analyses_tabulated_data()
{
    std::vector<numerical::Sample> samples;
    for (int degrees = 0; degrees < 360; degrees += 45)
    {
        const double x = degrees * pi / 180;
        samples.push_back(
            {static_cast<double>(degrees), 1 + 2 * std::cos(x) + 3 * std::sin(2 * x)});
    }
    const auto series = harmonic_analysis(samples, 2);
    CHECK(check::close(series.mean, 1, 1e-12));
    CHECK(check::close(series.harmonics[0].cosine, 2, 1e-12));
    CHECK(check::close(series.harmonics[0].sine, 0, 1e-12));
    CHECK(check::close(series.harmonics[1].cosine, 0, 1e-12));
    CHECK(check::close(series.harmonics[1].sine, 3, 1e-12));
    CHECK(harmonic_analysis(samples, 0).harmonics.empty());
    CHECK(check::throws<std::invalid_argument>([] { harmonic_analysis({}, 1); }));
    CHECK(check::throws<std::invalid_argument>([&] { harmonic_analysis(samples, -1); }));
}

} // namespace

int main()
{
    expands_a_rectified_sine();
    expands_a_sawtooth_on_a_shifted_interval();
    rejects_bad_functions();
    analyses_tabulated_data();
    return check::failures() == 0 ? 0 : 1;
}
