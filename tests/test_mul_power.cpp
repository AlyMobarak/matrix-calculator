#include "../matrix.hpp"
#include <cmath>
#include <iostream>

using namespace std;

bool approxEqual(float a, float b, float eps = 1e-3f) {
    return fabs(a - b) < eps;
}

bool matricesEqual(const Matrix &a, const Matrix &b) {
    if (!a.isValid() || !b.isValid())
        return false;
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

bool testValidMultiply() {
    Matrix mA("[1 2 3;4 5 6]");
    Matrix mB("[7 8;9 10;11 12]");
    Matrix expMul("[58 64;139 154]");
    Matrix resMul = mA * mB;
    bool pass = matricesEqual(resMul, expMul);
    cout << "Test 1 (Valid Multiplication): " << (pass ? "PASS" : "FAIL") << endl;
    return pass;
}

bool testExample2Power() {
    Matrix m1("[1 -2.5;4 5.2]");
    Matrix expPow("[-9 -15.5;24.8 17.04]");
    Matrix resPow = m1 ^ 2;
    bool pass = matricesEqual(resPow, expPow);
    cout << "Test 2 (Example 2 Power): " << (pass ? "PASS" : "FAIL") << endl;
    return pass;
}

bool testExample8MultiplyError() {
    Matrix a("[1 -2.5 3;4 5.25 6;7 8 9.12]");
    Matrix b("[3 4.2 10.2;12 -1 0]");
    Matrix resErr = a * b;
    bool pass = !resErr.isValid();
    cout << "Test 3 (Example 8 Multiply Size ERROR): " << (pass ? "PASS" : "FAIL") << endl;
    return pass;
}

bool testComplexMultiplyAndPower() {
    Matrix c1(1, 1), c2(1, 1);
    c1.set(0, 0, Complex(1, 2));
    c2.set(0, 0, Complex(3, 4));

    Matrix resC1 = c1 * c2;
    bool passC1 = resC1.isValid() &&
                  approxEqual(resC1.get(0, 0).getReal(), -5.0f) &&
                  approxEqual(resC1.get(0, 0).getImg(), 10.0f);
    cout << "Test 4 (Complex Multiplication): " << (passC1 ? "PASS" : "FAIL") << endl;

    Matrix resC2 = c1 ^ 2;
    bool passC2 = resC2.isValid() &&
                  approxEqual(resC2.get(0, 0).getReal(), -3.0f) &&
                  approxEqual(resC2.get(0, 0).getImg(), 4.0f);
    cout << "Test 5 (Complex Power): " << (passC2 ? "PASS" : "FAIL") << endl;

    return passC1 && passC2;
}

bool testPowerErrors() {
    Matrix nonSquare("[1 2 3;4 5 6]");
    bool pass1 = !(nonSquare ^ 2).isValid();
    cout << "Test 6 (Non-square Power ERROR): " << (pass1 ? "PASS" : "FAIL") << endl;

    Matrix m1("[1 -2.5;4 5.2]");
    bool pass2 = !(m1 ^ 0).isValid() && !(m1 ^ -2).isValid();
    cout << "Test 7 (Zero / Negative Power ERROR): " << (pass2 ? "PASS" : "FAIL") << endl;

    return pass1 && pass2;
}

bool testLargePower() {
    Matrix m("[1 1;0 1]");
    Matrix expected("[1 1000;0 1]");
    Matrix res = m ^ 1000;
    bool pass = matricesEqual(res, expected);
    cout << "Test 8 (Large Power ^1000): " << (pass ? "PASS" : "FAIL") << endl;
    return pass;
}

int main() {
    bool allPassed = true;
    allPassed &= testValidMultiply();
    allPassed &= testExample2Power();
    allPassed &= testExample8MultiplyError();
    allPassed &= testComplexMultiplyAndPower();
    allPassed &= testPowerErrors();
    allPassed &= testLargePower();

    return allPassed ? 0 : 1;
}
