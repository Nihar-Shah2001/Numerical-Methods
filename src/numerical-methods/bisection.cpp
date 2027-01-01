// Bisection method: finds a root of f(x) in an interval [a, b] where f changes sign.

#include <iostream>
#include <math.h>
#include <time.h>
using namespace std;
long double f(long double x)
{
    long double f;
    f = pow(x, 2) - (3 * x);
    return (f);
}
int main()
{
    std::cout << "Hello World!\n";
    long double a, b, error, c, newvalue;
    cout << "Please enter the Error limit: ";
    cin >> error;
    cout << "Enter the initial lower range value: ";
    cin >> a;
    cout << "Enter the initial upper range value: ";
    cin >> b;
    while (f(a) * f(b) > 0)
    {
        cout << "Error: Please enter other values of a and b: \n";
        cout << "Enter the initial lower range value: ";
        cin >> a;
        cout << "Enter the initial upper range value: ";
        cin >> b;
    }
    if (a > b)
    {
        long double temp;
        temp = a;
        a = b;
        b = temp;
    }
    int i = 0;
    cout << "\n\nWe find the intervals first: ";
    cout << "\n x = " << a << " Hence, f(" << a << ") = " << f(a);
    cout << "\n x = " << b << " Hence, f(" << b << ") = " << f(b);
    cout << "\n Now we do Iterations for Bisection Method: ";
    cout << "\n\n\t i \t a \t b \t xi \t f(xi)\n";
    do
    {
        i++;
        c = (a + b) / 2;
        cout << "\n \t " << i << " \t " << a << " \t " << b << " \t x" << i << " = (a+b)/2 = " << c
             << " \t f(x" << i << ") = " << f(c) << "\n";
        if (f(c) == 0)
        {
            newvalue = c;
            break;
        }
        if (f(c) * f(b) < 0)
        {
            a = c;
        }
        else
            b = c;
        newvalue = (a + b) / 2;
    } while (abs(newvalue - c) >= error);
    cout << "\n\n\tThe root of the equation is: " << newvalue;
    cout << "\n therefore, x = " << newvalue
         << " is one of the approximate real root of the given equation correct upto " << error
         << " decimal places. ";
    cout << "\n\n";
}
