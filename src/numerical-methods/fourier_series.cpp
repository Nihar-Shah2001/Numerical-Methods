// Fourier series coefficients of f(x) on [a, b], by trapezoidal integration.

#include <iostream>
#include <cmath>
using namespace std;
#define pi 3.14159265
long double f(long double x)
{
    return abs(sin(x));                          //WRITE YOUR FUNCTION HERE
}
long double a0Area(long double a, long double b,long double h=0.001)
{
    long double area = (f(a) + f(b)) * h / 2;
    for (long double i = a+h; i < b; i += h)
    {
        area += h * f(i);
    }
    return area;
}
long double anArea(long double a, long double b, int n,long double h=0.001)
{
    long double l{ (b - a) / 2 };
    long double area{ (h/2) * ((f(a) * cos(n * pi * a / l)) + (f(b) * cos(n*pi*b/l)))};
    for (long double i = a+h; i < b; i+=h)
    {
        area += h * f(i) * cos(n * pi * i / l);
    }
    return area;
}
long double bnArea(long double a, long double b, int n, long double h = 0.001)
{
    long double l{ (b - a) / 2 };
    long double area{ (h / 2) * ((f(a) * sin(n * pi * a / l)) + (f(b) * sin(n * pi * b / l))) };
    for (long double i = a + h; i < b; i += h)
    {
        area += h * f(i) * sin(n * pi * i / l);
    }
    return area;
}
int main()
{
    std::cout << "\t\n\tFOURIER SERIES FOR AN ARBITRARY FUNCTION\n";
    int n{ 10 };
    long double a{ 0 }, b{ 2 * pi }, l{ 0 };
    cout << "Enter the number of terms required: ";
    cin >> n;
    cout << "Enter the starting value: ";
    cin >> a;
    cout << "Enter the ending value: ";
    cin >> b;
    l = (b - a) / 2;
    cout << "f(x) = ";
    cout << a0Area(a, b, 0.0000001) / (b - a) << " + ";
    for (int i = 1; i <= n; i++)
    {
        cout << anArea(a, b, i, 0.0000001) * 2 / (b - a) << "cos(" << i * pi / l << "x)" << " + ";
        cout << bnArea(a, b, i, 0.0000001) * 2 / (b - a) << "sin(" << i * pi / l << "x)" << " + ";
    }
    cout << "\n\n\n";
}
