#include "../matrix.hpp"
#include <cmath>
#include <iostream>

using namespace std;

bool approxEqual(float a, float b, float eps = 1e-3f) {
    return fabs(a - b) < eps;
}

bool matricesEqual(const Matrix &a, const Matrix &b) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols())
        return false;
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            if (!approxEqual(a.get(i, j).getReal(), b.get(i, j).getReal()) ||
                !approxEqual(a.get(i, j).getImg(), b.get(i, j).getImg())) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    // Test 1: Example 2 (Power): [1 -2.5;4 5.2] ^ 2 = [-9 -15.5;24.8 17.04]
    Matrix m1(2, 2);
    m1.set(0, 0, Complex(1, 0));
    m1.set(0, 1, Complex(-2.5, 0));
    m1.set(1, 0, Complex(4, 0));
    m1.set(1, 1, Complex(5.2, 0));

    Matrix expected1(2, 2);
    expected1.set(0, 0, Complex(-9, 0));
    expected1.set(0, 1, Complex(-15.5, 0));
    expected1.set(1, 0, Complex(24.8, 0));
    expected1.set(1, 1, Complex(17.04, 0));

    Matrix res1 = m1 ^ 2;
    cout << "Test 1 (Example 2 Power): "
         << (matricesEqual(res1, expected1) ? "PASS" : "FAIL") << endl;

    // Test 2: Example 8 (Multiply dimension mismatch -> ERROR)
    Matrix a(3, 3), b(2, 3);
    Matrix res2 = a * b;
    cout << "Test 2 (Multiply Size Error): "
         << (!res2.isValid() ? "PASS" : "FAIL") << endl;

    // Test 3: Complex Multiplication: [1+2i] * [3+4i] = [-5+10i]
    Matrix c1(1, 1), c2(1, 1);
    c1.set(0, 0, Complex(1, 2));
    c2.set(0, 0, Complex(3, 4));
    Matrix res3 = c1 * c2;
    bool pass3 = res3.isValid() &&
                 approxEqual(res3.get(0, 0).getReal(), -5.0f) &&
                 approxEqual(res3.get(0, 0).getImg(), 10.0f);
    cout << "Test 3 (Complex Multiply): " << (pass3 ? "PASS" : "FAIL") << endl;

    // Test 4: Power Error (non-square matrix)
    Matrix nonSquare(2, 3);
    cout << "Test 4 (Non-square Power Error): "
         << (!(nonSquare ^ 2).isValid() ? "PASS" : "FAIL") << endl;

    // Test 5: Power Error (non-positive exponent)
    cout << "Test 5 (Zero/Negative Power Error): "
         << (!(m1 ^ 0).isValid() && !(m1 ^ -2).isValid() ? "PASS" : "FAIL")
         << endl;

    return 0;
}