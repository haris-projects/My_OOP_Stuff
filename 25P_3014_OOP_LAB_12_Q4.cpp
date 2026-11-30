#include <iostream>
#include <cmath>
using namespace std;

class Polynomial {
private:
    int degree;
    double* coeffs;   // coeffs[i] = coefficient of x^i

public:
    // Constructor
    Polynomial(int deg, const double* initCoeffs) : degree(deg), coeffs(nullptr) {
        if (deg < 0)
            throw invalid_argument("Degree cannot be negative");
        coeffs = new double[degree + 1];
        for (int i = 0; i <= degree; i++)
            coeffs[i] = initCoeffs[i];
    }

    // Deep copy constructor
    Polynomial(const Polynomial &other) : degree(other.degree), coeffs(nullptr) {
        coeffs = new double[degree + 1];
        for (int i = 0; i <= degree; i++)
            coeffs[i] = other.coeffs[i];
    }

    // Deep copy assignment
    Polynomial& operator=(const Polynomial &rhs) {
        if (this == &rhs)
            return *this;

        delete[] coeffs;
        degree = rhs.degree;
        coeffs = new double[degree + 1];
        for (int i = 0; i <= degree; i++)
            coeffs[i] = rhs.coeffs[i];
        return *this;
    }

    // Destructor
    ~Polynomial() {
        delete[] coeffs;
    }

    // P1 + P2 (degrees can differ)
    Polynomial operator+(const Polynomial &rhs) const {
        int maxDeg = (degree > rhs.degree) ? degree : rhs.degree;
        double* temp = new double[maxDeg + 1];

        for (int i = 0; i <= maxDeg; i++) {
            double a = (i <= degree) ? coeffs[i] : 0.0;
            double b = (i <= rhs.degree) ? rhs.coeffs[i] : 0.0;
            temp[i] = a + b;
        }

        Polynomial result(maxDeg, temp);
        delete[] temp;
        return result;
    }

    // P1 - P2 (degrees can differ)
    Polynomial operator-(const Polynomial &rhs) const {
        int maxDeg = (degree > rhs.degree) ? degree : rhs.degree;
        double* temp = new double[maxDeg + 1];

        for (int i = 0; i <= maxDeg; i++) {
            double a = (i <= degree) ? coeffs[i] : 0.0;
            double b = (i <= rhs.degree) ? rhs.coeffs[i] : 0.0;
            temp[i] = a - b;
        }

        Polynomial result(maxDeg, temp);
        delete[] temp;
        return result;
    }

    // poly * 3.5  (member)
    Polynomial operator*(double scalar) const {
        double* temp = new double[degree + 1];
        for (int i = 0; i <= degree; i++)
            temp[i] = coeffs[i] * scalar;

        Polynomial result(degree, temp);
        delete[] temp;
        return result;
    }

    // 3.5 * poly  (non-member friend)
    friend Polynomial operator*(double scalar, const Polynomial &p) {
        return p * scalar;
    }

    // p(x) evaluation using Horner's method
    double operator()(double x) const {
        double result = coeffs[degree];
        for (int i = degree - 1; i >= 0; i--)
            result = result * x + coeffs[i];
        return result;
    }

    // cout << p  ->  3x^2 + 2x - 5
    friend ostream& operator<<(ostream &os, const Polynomial &p) {
        bool first = true;

        for (int i = p.degree; i >= 0; i--) {
            double c = p.coeffs[i];
            if (c == 0) continue;

            // sign
            if (first) {
                if (c < 0) os << "-";
            } else {
                os << (c < 0 ? " - " : " + ");
            }

            double a = fabs(c);

            if (i == 0) {
                os << a;
            } else {
                if (a != 1) os << a;     // hide the coefficient when it is 1
                os << "x";
                if (i > 1) os << "^" << i;
            }
            first = false;
        }

        if (first) os << "0";   // all coefficients were zero
        return os;
    }
};

int main() {
    // P1 = 2x^2 + 3x + 1
    double c1[] = {1, 3, 2};
    Polynomial P1(2, c1);

    // P2 = x^3 - 4x + 5
    double c2[] = {5, -4, 0, 1};
    Polynomial P2(3, c2);

    cout << "P1 = " << P1 << endl;
    cout << "P2 = " << P2 << endl;

    cout << "\n--- Addition / Subtraction (different degrees) ---" << endl;
    cout << "P1 + P2 = " << (P1 + P2) << endl;
    cout << "P1 - P2 = " << (P1 - P2) << endl;

    cout << "\n--- Scalar multiplication (both sides) ---" << endl;
    cout << "P1 * 3.5 = " << (P1 * 3.5) << endl;
    cout << "2.0 * P1 = " << (2.0 * P1) << endl;

    cout << "\n--- Required: P3 = (2.0 * P1) + P2 ---" << endl;
    Polynomial P3 = (2.0 * P1) + P2;
    cout << "P3 = " << P3 << endl;
    cout << "P3(3.0) = " << P3(3.0) << endl;

    cout << "\n--- Evaluation ---" << endl;
    cout << "P1(2.0) = " << P1(2.0) << endl;
    cout << "P2(2.0) = " << P2(2.0) << endl;

    cout << "\n--- Deep copy / assignment ---" << endl;
    Polynomial copy(P1);          // copy constructor
    double z[] = {0};
    Polynomial A(0, z);           // starts as the zero polynomial
    cout << "A = " << A << endl;
    A = P3;                       // assignment (A grows from degree 0 to 3)
    cout << "A = P3 -> A = " << A << endl;
    P3 = P3;                      // self-assignment
    cout << "After P3 = P3 -> P3 = " << P3 << endl;
    cout << "copy of P1 = " << copy << endl;

    cout << "\n--- Edge case ---" << endl;
    try {
        Polynomial bad(-1, c1);
    } catch (const invalid_argument &e) {
        cout << "Caught: " << e.what() << endl;
    }

    return 0;
}