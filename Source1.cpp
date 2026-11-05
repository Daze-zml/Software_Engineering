#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

double calculateY(double x, int n)
{
    if (x < 1)
    {
        double y = 1.0;
        for (int i = 2; i <= n - 3; i++)
        {
            y *= (x * x + 2 * x) / i;
        }
        return y;
    }
    else
    {
        if (abs(x) < 1e-9)
        {
            return 0.0;
        }

        double y = 6.0 / x;

        for (int j = 2; j <= n - 4; j++)
        {
            double product = 1.0;

            for (int i = 0; i <= n; i++)
            {
                if (i + j == 0)
                {
                    product *= (x - 7.0);
                }
                else
                {
                    product *= x - (double)(i * j) / (i + j) - 7.0;
                }
            }

            y += product;
        }
        return y;
    }
}

int main()
{
    double a, b, step;
    int n;

    cout << "Variant 8" << endl;
    cout << "Enter n (n >= 5): ";
    cin >> n;

    if (n < 5)
    {
        cout << "Error: n must be >= 5." << endl;
        return 0;
    }

    cout << "Enter start of range a: ";
    cin >> a;

    cout << "Enter end of range b: ";
    cin >> b;

    cout << "Enter step: ";
    cin >> step;

    if (step <= 0 || a > b)
    {
        cout << "Error: invalid range or step." << endl;
        return 0;
    }

    cout << fixed << setprecision(6);
    cout << "\nResults:\n";
    cout << "x\t\ty\n";

    for (double x = a; x <= b + step / 1000.0; x += step)
    {
        double y = calculateY(x, n);
        cout << x << "\t\t" << y << endl;
    }

    return 0;
}
