#include "numerical/collatz.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>

namespace numerical
{

int collatz_steps(std::uint64_t n)
{
    if (n == 0)
    {
        throw std::invalid_argument("the starting number must be positive");
    }
    constexpr std::uint64_t largest_odd = (std::numeric_limits<std::uint64_t>::max() - 1) / 3;
    int steps = 0;
    while (n != 1)
    {
        if (n % 2 == 0)
        {
            n /= 2;
        }
        else
        {
            if (n > largest_odd)
            {
                throw std::overflow_error("the Collatz sequence does not fit in 64 bits");
            }
            n = 3 * n + 1;
        }
        ++steps;
    }
    return steps;
}

} // namespace numerical
