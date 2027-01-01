// Ranks alternatives by net outranking flow. See docs/promethee.md.

#include "numerical/promethee.hpp"
#include "console.hpp"

#include "decision_console.hpp"

namespace
{

void promethee()
{
    console::report_ratings("Net flow", numerical::promethee(console::ask_decision_problem()));
}

} // namespace

int main()
{
    return console::run(promethee);
}
