/// @file
/// Minimal checks for the unit tests. A failure is reported and makes the test program fail.

#pragma once

#include <cmath>
#include <iostream>

namespace check
{

/// Counts the failed checks.
/// @return The number of failures so far, which can be changed.
inline int& failures()
{
    static int count = 0;
    return count;
}

/// Records the outcome of one check.
/// @param passed Whether it passed.
/// @param description What was checked.
/// @param file Source file of the check.
/// @param line Line of the check.
inline void record(bool passed, const char* description, const char* file, int line)
{
    if (!passed)
    {
        ++failures();
        std::cerr << file << ':' << line << ": failed: " << description << '\n';
    }
}

/// Tells whether two numbers differ by at most a tolerance.
/// @param actual Computed number.
/// @param expected Expected number.
/// @param tolerance Largest allowed difference.
/// @return True if they are close. Never true for NaN.
inline bool close(double actual, double expected, double tolerance)
{
    return std::abs(actual - expected) <= tolerance;
}

/// Tells whether a call throws an exception of a given type.
/// @tparam Exception Expected type.
/// @param call Function to call.
/// @return True if it throws that type. Other exceptions pass through.
template <typename Exception, typename Call> bool throws(const Call& call)
{
    try
    {
        call();
    }
    catch (const Exception&)
    {
        return true;
    }
    return false;
}

} // namespace check

/// Checks that a condition is true.
#define CHECK(...) check::record((__VA_ARGS__), #__VA_ARGS__, __FILE__, __LINE__)
