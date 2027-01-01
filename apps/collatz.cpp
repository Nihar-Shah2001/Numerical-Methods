// Writes the Collatz stopping time of every integer from 2 to 9999. See docs/collatz.md.

#include "numerical/collatz.hpp"

#include "console.hpp"

#include <cstdint>
#include <sstream>

namespace
{

constexpr int largest = 9999;

void collatz()
{
    std::ostringstream lines;
    for (int n = 2; n <= largest; ++n)
    {
        lines << n << ' ' << numerical::collatz_steps(static_cast<std::uint64_t>(n)) << '\n';
    }
    console::write_file("Collatzfile.txt", lines.str());
}

} // namespace

int main()
{
    return console::run(collatz);
}
