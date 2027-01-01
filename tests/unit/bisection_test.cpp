#include "numerical/bisection.hpp"

#include "check.hpp"

#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>

using numerical::bisect;

namespace
{

double parabola(double x)
{
    return x * x - 3 * x;
}

void finds_roots()
{
    CHECK(check::close(bisect(parabola, 2, 5, 1e-10).root, 3, 1e-10));
    CHECK(check::close(bisect(parabola, 5, 2, 1e-10).root, 3, 1e-10));
    CHECK(check::close(bisect([](double x) { return -x + 1; }, -7, 4, 1e-10).root, 1, 1e-10));
    CHECK(check::close(bisect([](double x) { return std::cos(x); }, 1, 2, 1e-10).root,
                       std::acos(0.0), 1e-10));
}

void accepts_roots_at_the_ends_and_the_middle()
{
    CHECK(bisect(parabola, 1, 3, 0.1).root == 3);
    CHECK(bisect(parabola, 3, 4, 0.1).root == 3);
    CHECK(bisect(parabola, 1, 3, 0.1).steps.empty());
    CHECK(bisect(parabola, 2, 4, 0.1).root == 3);
    CHECK(bisect(parabola, 2, 4, 0.1).steps.size() == 1);
}

void halves_the_interval_each_step()
{
    const auto steps = bisect(parabola, 2, 5, 1e-6).steps;
    CHECK(steps.size() > 10);
    for (std::size_t i = 1; i < steps.size(); ++i)
    {
        const double before = steps[i - 1].upper - steps[i - 1].lower;
        CHECK(check::close(steps[i].upper - steps[i].lower, before / 2, 1e-12));
        CHECK(steps[i].lower <= 3 && steps[i].upper >= 3);
    }
}

void stops_when_the_tolerance_is_below_the_precision()
{
    CHECK(check::close(bisect([](double x) { return x * x - 2; }, 1, 2, 1e-300).root,
                       std::sqrt(2.0), 1e-15));
}

void rejects_bad_input()
{
    const double infinity = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    CHECK(check::throws<std::invalid_argument>([] { bisect(parabola, 4, 5, 0.1); }));
    CHECK(check::throws<std::invalid_argument>([] { bisect(parabola, 2, 5, 0); }));
    CHECK(check::throws<std::invalid_argument>([=] { bisect(parabola, 2, 5, nan); }));
    CHECK(check::throws<std::invalid_argument>([=] { bisect(parabola, 2, infinity, 0.1); }));
    const auto undefined_inside = [=](double x) { return std::abs(x) < 1 ? nan : x; };
    CHECK(check::throws<std::runtime_error>([=] { bisect(undefined_inside, -2, 2, 0.1); }));
}

} // namespace

int main()
{
    finds_roots();
    accepts_roots_at_the_ends_and_the_middle();
    halves_the_interval_each_step();
    stops_when_the_tolerance_is_below_the_precision();
    rejects_bad_input();
    return check::failures() == 0 ? 0 : 1;
}
