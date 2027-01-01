// Checks that crossover only swaps bits between candidates, and never loses or duplicates any.

#define main genetic_algorithm_main
#include "genetic_algorithm.cpp"
#undef main

int main()
{
    const short int l = 8, popsize = 20;
    for (int seed = 0; seed < 100; seed++)
    {
        srand(seed);
        // Label every position with its candidate, so each column holds 0 to popsize - 1 once.
        vector<vector<long double>> parameters(5, vector<long double>(l * popsize));
        for (auto& bits : parameters)
        {
            for (int i = 0; i < l * popsize; i++)
            {
                bits[i] = i / l;
            }
        }
        const vector<long double> before = parameters[0];
        SinglePointCrossover(parameters[0].data(), parameters[1].data(), parameters[2].data(),
                             parameters[3].data(), parameters[4].data(), l, popsize);
        for (const auto& bits : parameters)
        {
            if (bits == before)
            {
                cout << "Seed " << seed << ": crossover changed nothing\n";
                return 1;
            }
            for (int column = 0; column < l; column++)
            {
                vector<bool> seen(popsize, false);
                for (int i = 0; i < popsize; i++)
                {
                    seen[static_cast<int>(bits[i * l + column])] = true;
                }
                if (find(seen.begin(), seen.end(), false) != seen.end())
                {
                    cout << "Seed " << seed << ": a candidate's bit was lost\n";
                    return 1;
                }
            }
        }
    }
}
