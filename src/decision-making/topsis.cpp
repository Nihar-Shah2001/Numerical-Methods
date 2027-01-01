// TOPSIS: ranks alternatives by closeness to the ideal and negative-ideal solutions.

#include <cmath>
#include <fstream>
#include <iostream>
using namespace std;
int main()
{
    cout << "TOPSIS: reads Data.txt, Quality.txt and Weights.txt from the current directory and "
            "writes Results.txt.\n";
    unsigned short int Criterias, Decision_makers, p;
    cout << "Please enter the number of Criteias: ";
    cin >> Criterias;
    cout << "Please Enter the Number of Decision_makers: ";
    cin >> Decision_makers;
    p = Decision_makers * Criterias;
    long double* Decision_Matrix = new long double[p];
    long double* root = new long double[Criterias];
    long double* max = new long double[Criterias];
    long double* min = new long double[Criterias];
    long double* ideal_solution = new long double[p];
    long double* negative_solution = new long double[p];
    long double* ideal = new long double[Decision_makers];
    long double* negative_sol = new long double[Decision_makers];
    long double* ideal_sol = new long double[Decision_makers];
    long double* weights = new long double[Criterias];
    unsigned short int* quality = new unsigned short int[Criterias];
    long double values, rms = 0, sum1 = 0, sum2 = 0, best_sol = 0;
    long double weight1;
    unsigned short int i = 0, j = 0, k = 0, quality1;
    ifstream indata, inquality, inweights;
    ofstream Results;
    indata.open("Data.txt");
    inquality.open("Quality.txt");
    inweights.open("Weights.txt");
    indata >> values;
    inquality >> quality1;
    inweights >> weight1;
    for (i = 0; i < Criterias; i++)
    {
        for (j = 0; j < Decision_makers; j++)
        {
            Decision_Matrix[i * Decision_makers + j] = values;
            indata >> values;
        }
        weights[i] = weight1;
        inweights >> weight1;
        quality[i] = quality1;
        inquality >> quality1;
    }
    indata.close();
    inquality.close();
    inweights.close();
    for (i = 0; i < Criterias; i++)
    {
        rms = 0;
        for (j = 0; j < Decision_makers; j++)
        {
            rms += pow(Decision_Matrix[i * Decision_makers + j], 2);
        }
        rms = sqrt(rms);
        root[i] = rms;
    }
    for (i = 0; i < Criterias; i++)
    {
        for (j = 0; j < Decision_makers; j++)
        {
            Decision_Matrix[i * Decision_makers + j] =
                ((weights[i]) * (Decision_Matrix[i * Decision_makers + j])) / (root[i]);
        }
    }
    for (i = 0; i < Criterias; i++)
    {
        max[i] = Decision_Matrix[i * Decision_makers + 0];
        min[i] = Decision_Matrix[i * Decision_makers + 0];
        for (j = 0; j < Decision_makers; j++)
        {
            if (max[i] < Decision_Matrix[i * Decision_makers + j])
            {
                max[i] = Decision_Matrix[i * Decision_makers + j];
            }
            if (min[i] > Decision_Matrix[i * Decision_makers + j])
            {
                min[i] = Decision_Matrix[i * Decision_makers + j];
            }
        }
    }
    for (i = 0; i < Criterias; i++)
    {
        for (j = 0; j < Decision_makers; j++)
        {
            if (quality[i] == 1)
            {
                ideal_solution[i * Decision_makers + j] =
                    pow((Decision_Matrix[i * Decision_makers + j] - max[i]), 2);
                negative_solution[i * Decision_makers + j] =
                    pow(Decision_Matrix[i * Decision_makers + j] - min[i], 2);
            }
            else
            {
                ideal_solution[i * Decision_makers + j] =
                    pow(Decision_Matrix[i * Decision_makers + j] - min[i], 2);
                negative_solution[i * Decision_makers + j] =
                    pow(Decision_Matrix[i * Decision_makers + j] - max[i], 2);
            }
        }
    }
    for (i = 0; i < Decision_makers; i++)
    {
        sum1 = 0;
        sum2 = 0;
        for (j = 0; j < Criterias; j++)
        {
            sum1 += ideal_solution[j * Decision_makers + i];
            sum2 += negative_solution[j * Decision_makers + i];
        }
        sum1 = sqrt(sum1);
        sum2 = sqrt(sum2);
        ideal[i] = sum1;
        negative_sol[i] = sum2;
    }
    k = 0;
    for (i = 0; i < Decision_makers; i++)
    {
        if (best_sol < ((negative_sol[i]) / (ideal[i] + negative_sol[i])))
        {
            best_sol = (negative_sol[i] / (ideal[i] + negative_sol[i]));
            k = i + 1;
        }
        ideal_sol[i] = ((negative_sol[i]) / (ideal[i] + negative_sol[i]));
    }
    Results.open("Results.txt");
    for (i = 0; i < Decision_makers; i++)
    {
        Results << "The Result for Criteria no. " << i + 1 << " is: ";
        Results << ideal_sol[i];
        Results << "\n";
    }
    Results << "The best solution is of Alternative no. ";
    Results << k;
    Results << " and the values is: ";
    Results << best_sol;
    Results.close();
}
