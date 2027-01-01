#include "numerical/collatz.hpp"

#include "check.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>

using numerical::collatz_steps;

int main()
{
    CHECK(collatz_steps(1) == 0);
    CHECK(collatz_steps(2) == 1);
    CHECK(collatz_steps(3) == 7);
    CHECK(collatz_steps(27) == 111);
    CHECK(collatz_steps(std::uint64_t{1} << 63U) == 63);
    CHECK(check::throws<std::invalid_argument>([] { collatz_steps(0); }));
    CHECK(check::throws<std::overflow_error>(
        [] { collatz_steps(std::numeric_limits<std::uint64_t>::max()); }));
    return check::failures() == 0 ? 0 : 1;
}
