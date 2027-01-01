// Collatz conjecture: writes the stopping time of every integer from 2 to 9999 to Collatzfile.txt.

#include <cstdlib>
#include <fstream>
#include <iostream>
using namespace std;

int collatz(int n)
{
    int count = 0;
    while (n != 1)
    {
        //cout << n << " ";
        count++;
        if (n % 2 == 0)
        {
            n = n / 2;
        }
        else
        {
            n = 3 * n + 1;
        }
    }
    return count;
}

int main()
{
    ofstream fout;
    fout.open("Collatzfile.txt");
    if (fout.fail())
    {
        cout << "Error in opening file!";
        exit(1);
    }
    for (int i = 2; i < 10000; i++)
    {
        fout << i << " " << collatz(i);
        fout << "\n";
    }
    fout.close();
    return 0;
}
