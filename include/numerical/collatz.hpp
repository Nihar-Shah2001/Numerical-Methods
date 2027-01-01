/// @file
/// Stopping times of the Collatz map.

#pragma once

#include <cstdint>

namespace numerical
{

/// Counts the steps a number takes to reach 1 under the Collatz map.
///
/// The map sends n to n / 2 if n is even and to 3n + 1 if n is odd.
/// @param n Starting number.
/// @return Number of steps, which is 0 when @p n is 1.
/// @throws std::invalid_argument If @p n is 0, which never reaches 1.
/// @throws std::overflow_error If a value on the way does not fit in 64 bits.
int collatz_steps(std::uint64_t n);

} // namespace numerical
