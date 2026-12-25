#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <cmath>
#include <clocale>
#include <stdexcept>

using namespace std;

struct Parameters {
    double a = -2.0;
    double b = 2.0;
    double h = 0.5;
    int n = 6;
};

struct Result {
    double x;
    double y;
    bool valid;
    string note;
};

const double EPS = 1e-12;

void line(char ch = '=', int width = 66) {
    for (int i = 0; i < width; ++i) cout << ch;
    cout << '\n';
}

void header() {
    cout << "\n";
    line('=');
    cout << "                 FUNCTION TABLE CALCULATOR\n";
    cout << "                     Software Engineering\n";
    cout << "                       Individual task 8\n";
    line('=');
}

void pauseScreen() {
    cout << "\nPress Enter to return to the menu...";
    string unused;
    getline(cin, unused);
}

bool readDouble(const string& prompt, double& value) {
    while (true) {
        cout << prompt;
        string input;
        if (!getline(cin, input)) return false;
        stringstream ss(input);
        char extra;
        if ((ss >> value) && !(ss >> extra) && isfinite(value)) return true;
        cout << "  [!] Invalid number. Example: -2 or 0.5. Try again.\n";
    }
}

bool readInt(const string& prompt, int& value) {
    while (true) {
        cout << prompt;
        string input;
        if (!getline(cin, input)) return false;
        stringstream ss(input);
        char extra;
        if ((ss >> value) && !(ss >> extra)) return true;
        cout << "  [!] Enter a whole number. Try again.\n";
    }
}

bool validate(const Parameters& p, string& error) {
    if (!isfinite(p.a) || !isfinite(p.b) || !isfinite(p.h)) {
        error = "All interval values must be finite numbers."; return false;
    }
    if (p.h <= 0) { error = "Step h must be greater than zero."; return false; }
    if (p.a > p.b) { error = "Start value a must not be greater than end value b."; return false; }
    if (p.n < 6) { error = "Parameter n must be at least 6 for the specified formula."; return false; }
    if ((p.b - p.a) / p.h > 100000.0) {
        error = "This interval would produce too many rows. Increase h or reduce the interval."; return false;
    }
    return true;
}

// Variant 8:
// x < 1: y = product(i=2..n-3) ((x*x + 2*x) / i)
// x >= 1: y = 6/x + sum(j=2..n-4) product(i=0..n) (x - (i*j)/(i+j) - 7)
double calculateFunction(double x, int n) {
    if (!isfinite(x)) {
        throw invalid_argument("x must be a finite number.");
    }
    if (n < 6) {
        throw invalid_argument("Parameter n must be at least 6.");
    }

    double y = 0.0;

    if (x < 1.0) {
        y = 1.0;
        for (int i = 2; i <= n - 3; ++i) {
            y *= (x * x + 2.0 * x) / i;
            if (!isfinite(y)) {
                throw overflow_error("Calculation overflow.");
            }
        }
    }
    else {
        y = 6.0 / x;
        for (int j = 2; j <= n - 4; ++j) {
            double product = 1.0;
            for (int i = 0; i <= n; ++i) {
                double denominator = static_cast<double>(i + j);
                product *= x -
                    (static_cast<double>(i) * j) / denominator - 7.0;

                if (!isfinite(product)) {
                    throw overflow_error("Calculation overflow.");
                }
            }
            y += product;
            if (!isfinite(y)) {
                throw overflow_error("Calculation overflow.");
            }
        }
    }

    return y;
}

vector<Result> calculateTable(const Parameters& p) {
    string error;

    if (!validate(p, error)) {
        throw invalid_argument(error);
    }

    vector<Result> rows;

    const long long count =
        static_cast<long long>(floor((p.b - p.a) / p.h + 1e-10)) + 1;

    rows.reserve(static_cast<size_t>(count));

    for (long long k = 0; k < count; ++k) {
        double x = p.a + static_cast<double>(k) * p.h;

        if (x > p.b + fabs(p.h) * 1e-9) {
            break;
        }

        try {
            double y = calculateFunction(x, p.n);
            rows.push_back({ x, y, true, "OK" });
        }
        catch (const overflow_error& e) {
            rows.push_back({ x, 0.0, false, e.what() });
        }
    }

    return rows;
}

void showParameters(const Parameters& p) {
    cout << fixed << setprecision(4);
    cout << "Current parameters: a = " << p.a << ", b = " << p.b
         << ", h = " << p.h << ", n = " << p.n << "\n";
}

void showTable(const vector<Result>& rows) {
    line('-');
    cout << left << setw(5) << "No." << setw(18) << "x" << setw(28) << "y(x)" << "Status\n";
    line('-');
    cout << fixed << setprecision(6);
    for (size_t i = 0; i < rows.size(); ++i) {
        cout << left << setw(5) << (i + 1) << setw(18) << rows[i].x;
        if (rows[i].valid) cout << setw(28) << rows[i].y << "OK\n";
        else cout << setw(28) << "N/A" << rows[i].note << "\n";
    }
    line('-');
    cout << "Rows calculated: " << rows.size() << "\n";
}

bool saveTable(const vector<Result>& rows, const Parameters& p, const string& filename) {
    ofstream out(filename);
    if (!out) return false;
    out << "FUNCTION TABLE CALCULATOR - VARIANT 8\n";
    out << "a=" << p.a << " b=" << p.b << " h=" << p.h << " n=" << p.n << "\n\n";
    out << left << setw(8) << "No." << setw(20) << "x" << setw(28) << "y(x)" << "Status\n";
    out << fixed << setprecision(10);
    for (size_t i = 0; i < rows.size(); ++i) {
        out << left << setw(8) << (i + 1) << setw(20) << rows[i].x;
        if (rows[i].valid) out << setw(28) << rows[i].y << "OK\n";
        else out << setw(28) << "N/A" << rows[i].note << "\n";
    }
    return static_cast<bool>(out);
}

bool loadParameters(const string& filename, Parameters& p, string& error) {
    ifstream in(filename);
    if (!in) { error = "Could not open '" + filename + "'. Check that the file exists."; return false; }
    Parameters candidate;
    if (!(in >> candidate.a >> candidate.b >> candidate.h >> candidate.n)) {
        error = "File format is incorrect. Expected four values: a b h n"; return false;
    }
    if (!validate(candidate, error)) return false;
    p = candidate;
    return true;
}

void enterParameters(Parameters& p) {
    Parameters candidate;
    cout << "\nINPUT PARAMETERS\n";
    line('-');
    cout << "Enter the interval and formula parameter.\n";
    if (!readDouble("Start value a: ", candidate.a)) return;
    if (!readDouble("End value   b: ", candidate.b)) return;
    if (!readDouble("Step        h: ", candidate.h)) return;
    if (!readInt("Parameter   n: ", candidate.n)) return;
    string error;
    if (!validate(candidate, error)) {
        cout << "\n[!] Parameters were not saved: " << error << "\n";
    } else {
        p = candidate;
        cout << "\n[OK] Parameters saved successfully.\n";
        showParameters(p);
    }
    pauseScreen();
}

void helpScreen() {
    cout << "\nHELP AND FORMULA\n";
    line('-');
    cout << "This program calculates y(x) for x from a to b with step h.\n\n";
    cout << "VARIANT 8\n";
    cout << "For x < 1:\n";
    cout << "  y = product, i = 2..n-3, of ((x^2 + 2*x) / i)\n\n";
    cout << "For x >= 1:\n";
    cout << "  y = 6/x + sum, j = 2..n-4, of the inner product\n";
    cout << "  product, i = 0..n, of (x - (i*j)/(i+j) - 7)\n\n";
    cout << "INPUT RULES\n";
    cout << "  * a must be less than or equal to b.\n";
    cout << "  * h must be greater than 0.\n";
    cout << "  * n must be at least 6.\n";
    cout << "  * File input.txt contains four values in this order: a b h n\n";
    cout << "    Example: -2 2 0.5 6\n";
    cout << "  * Results can be saved to results.txt.\n";
    pauseScreen();
}

#ifndef UNIT_TEST
int main() {
    setlocale(LC_ALL, "");
    Parameters parameters;
    vector<Result> lastResults;
    bool hasResults = false;

    while (true) {
        header();
        showParameters(parameters);
        cout << "\nMAIN MENU\n";
        line('-');
        cout << "  1. Enter parameters from keyboard\n";
        cout << "  2. Load parameters from input.txt\n";
        cout << "  3. Calculate and display the table\n";
        cout << "  4. Save last table to results.txt\n";
        cout << "  5. Help / formula / input rules\n";
        cout << "  0. Exit\n";
        line('-');
        cout << "Choose an option: ";
        string choice;
        if (!getline(cin, choice)) break;

        if (choice == "1") {
            enterParameters(parameters);
            hasResults = false;
        } else if (choice == "2") {
            string error;
            if (loadParameters("input.txt", parameters, error)) {
                hasResults = false;
                cout << "\n[OK] Parameters loaded from input.txt\n";
                showParameters(parameters);
            } else {
                cout << "\n[!] " << error << "\n";
                cout << "Create input.txt with four values: a b h n\n";
            }
            pauseScreen();
        } else if (choice == "3") {
            string error;
            if (!validate(parameters, error)) {
                cout << "\n[!] Cannot calculate: " << error << "\n";
                pauseScreen();
                continue;
            }
            lastResults = calculateTable(parameters);
            hasResults = true;
            cout << "\nRESULT TABLE\n";
            showParameters(parameters);
            showTable(lastResults);
            cout << "\nSave this table to results.txt? (y/n): ";
            string answer;
            getline(cin, answer);
            if (answer == "y" || answer == "Y" || answer == "yes" || answer == "YES") {
                if (saveTable(lastResults, parameters, "results.txt"))
                    cout << "[OK] Saved to results.txt\n";
                else cout << "[!] Could not write results.txt. Check folder permissions.\n";
            }
            pauseScreen();
        } else if (choice == "4") {
            if (!hasResults) {
                cout << "\n[!] There is no calculated table yet. Choose option 3 first.\n";
            } else if (saveTable(lastResults, parameters, "results.txt")) {
                cout << "\n[OK] Table saved to results.txt\n";
            } else {
                cout << "\n[!] Could not write results.txt. Check folder permissions.\n";
            }
            pauseScreen();
        } else if (choice == "5") {
            helpScreen();
        } else if (choice == "0") {
            cout << "\nThank you for using Function Table Calculator. Goodbye!\n";
            break;
        } else {
            cout << "\n[!] Unknown menu option. Enter 0, 1, 2, 3, 4, or 5.\n";
            pauseScreen();
        }
    }
    return 0;
}
#endif