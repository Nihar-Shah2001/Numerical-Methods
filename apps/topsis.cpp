// Ranks alternatives by closeness to the ideal solution. See docs/topsis.md.

#include "numerical/topsis.hpp"
#include "console.hpp"

#include "decision_console.hpp"

namespace
{

void topsis()
{
    console::report_ratings("Closeness", numerical::topsis(console::ask_decision_problem()));
}

} // namespace

int main()
{
    return console::run(topsis);
}
