#include <iostream>
#include <cmath>
#include "../matrix.hpp"
#include "../complex.hpp"

using namespace std;

const float EPSILON = 1e-4f;
int totalTests = 0;
int passedTests = 0;

bool complexEquals(const Complex& actual, const Complex& expected) {
    if (actual.magnitude() < 0 || expected.magnitude() < 0)
        return false;
    return (actual - expected).magnitude() < EPSILON;
}

void checkTest(const string& name, bool passed) {
    ++totalTests;
    if (passed) {
        ++passedTests;
        cout << "[PASS] " << name << '\n';
    } else {
        cout << "[FAIL] " << name << '\n';
    }
}

bool matricesEqual(const Matrix& actual, const Matrix& expected) {
    if (!actual.isValid() || !expected.isValid() ||
        actual.getRows() != expected.getRows() ||
        actual.getCols() != expected.getCols())
        return false;

    for (int r = 0; r < actual.getRows(); ++r)
        for (int c = 0; c < actual.getCols(); ++c)
            if (!complexEquals(actual.get(r, c), expected.get(r, c)))
                return false;

    return true;
}

void printMatrix(const string& name, const Matrix& matrix) {
    cout << "\n" << name << ":\n"
         << matrix.getStringRepresentation() << '\n';
}

void testDeterminant(const string& name, const Matrix& matrix,
                     const Complex& expected) {
    Complex actual = matrix.getDeterminant();

    cout << "\n" << name << "\nExpected: "
         << expected.getStringRepresentation()
         << "\nActual:   " << actual.getStringRepresentation() << '\n';

    checkTest(name, complexEquals(actual, expected));
}

// Group 1: real addition and subtraction.
void testRealAdditionAndSubtraction() {
    Matrix A(2, 2), B(2, 2);
    A.set(0, 0, Complex(1, 0)); A.set(0, 1, Complex(2, 0));
    A.set(1, 0, Complex(3, 0)); A.set(1, 1, Complex(4, 0));
    B.set(0, 0, Complex(5, 0)); B.set(0, 1, Complex(6, 0));
    B.set(1, 0, Complex(7, 0)); B.set(1, 1, Complex(8, 0));

    Matrix expectedAdd(2, 2), expectedSub(2, 2);
    expectedAdd.set(0, 0, Complex(6, 0));
    expectedAdd.set(0, 1, Complex(8, 0));
    expectedAdd.set(1, 0, Complex(10, 0));
    expectedAdd.set(1, 1, Complex(12, 0));

    expectedSub.set(0, 0, Complex(-4, 0));
    expectedSub.set(0, 1, Complex(-4, 0));
    expectedSub.set(1, 0, Complex(-4, 0));
    expectedSub.set(1, 1, Complex(-4, 0));

    Matrix addResult = A + B;
    Matrix subResult = A - B;
    printMatrix("A + B", addResult);
    printMatrix("A - B", subResult);
    checkTest("2x2 real matrix addition", matricesEqual(addResult, expectedAdd));
    checkTest("2x2 real matrix subtraction", matricesEqual(subResult, expectedSub));
}

// Group 2: complex addition and subtraction.
void testComplexAdditionAndSubtraction() {
    Matrix X(2, 2), Y(2, 2);
    X.set(0, 0, Complex(1, 1)); X.set(0, 1, Complex(2, 0));
    X.set(1, 0, Complex(3, 0)); X.set(1, 1, Complex(1, -1));
    Y.set(0, 0, Complex(2, -1)); Y.set(0, 1, Complex(1, 1));
    Y.set(1, 0, Complex(1, 0)); Y.set(1, 1, Complex(2, 0));

    Matrix expectedAdd(2, 2), expectedSub(2, 2);
    expectedAdd.set(0, 0, Complex(3, 0));
    expectedAdd.set(0, 1, Complex(3, 1));
    expectedAdd.set(1, 0, Complex(4, 0));
    expectedAdd.set(1, 1, Complex(3, -1));

    expectedSub.set(0, 0, Complex(-1, 2));
    expectedSub.set(0, 1, Complex(1, -1));
    expectedSub.set(1, 0, Complex(2, 0));
    expectedSub.set(1, 1, Complex(-1, -1));

    Matrix addResult = X + Y;
    Matrix subResult = X - Y;
    printMatrix("Complex X + Y", addResult);
    printMatrix("Complex X - Y", subResult);
    checkTest("Complex matrix addition", matricesEqual(addResult, expectedAdd));
    checkTest("Complex matrix subtraction", matricesEqual(subResult, expectedSub));
}

// Group 3: determinant tests, split into functions to reduce peak stack usage.
void testBasicDeterminants() {
    Matrix A(2, 2);
    A.set(0, 0, Complex(1, 0)); A.set(0, 1, Complex(2, 0));
    A.set(1, 0, Complex(3, 0)); A.set(1, 1, Complex(4, 0));
    testDeterminant("det(A) expected -2", A, Complex(-2, 0));

    Matrix B(2, 2);
    B.set(0, 0, Complex(5, 0)); B.set(0, 1, Complex(6, 0));
    B.set(1, 0, Complex(7, 0)); B.set(1, 1, Complex(8, 0));
    testDeterminant("det(B) expected -2", B, Complex(-2, 0));
}

void testSingularDeterminant() {
    Matrix C(2, 2);
    C.set(0, 0, Complex(1, 0)); C.set(0, 1, Complex(2, 0));
    C.set(1, 0, Complex(2, 0)); C.set(1, 1, Complex(4, 0));
    testDeterminant("Singular 2x2 determinant expected 0", C, Complex(0, 0));
}

void testRowSwapDeterminant() {
    Matrix D(2, 2);
    D.set(0, 0, Complex(0, 0)); D.set(0, 1, Complex(1, 0));
    D.set(1, 0, Complex(2, 0)); D.set(1, 1, Complex(3, 0));
    testDeterminant("Determinant requiring row swap expected -2",
                    D, Complex(-2, 0));
}

void testThreeByThreeDeterminant() {
    Matrix E(3, 3);
    E.set(0, 0, Complex(1, 0)); E.set(0, 1, Complex(2, 0));
    E.set(0, 2, Complex(3, 0)); E.set(1, 0, Complex(0, 0));
    E.set(1, 1, Complex(1, 0)); E.set(1, 2, Complex(4, 0));
    E.set(2, 0, Complex(5, 0)); E.set(2, 1, Complex(6, 0));
    E.set(2, 2, Complex(0, 0));
    testDeterminant("3x3 determinant expected 1", E, Complex(1, 0));
}

void testComplexDeterminant() {
    // det([[1+i, 2], [3, 2-i]]) = (1+i)(2-i)-6 = -3+i.
    Matrix G(2, 2);
    G.set(0, 0, Complex(1, 1)); G.set(0, 1, Complex(2, 0));
    G.set(1, 0, Complex(3, 0)); G.set(1, 1, Complex(2, -1));
    testDeterminant("Complex 2x2 determinant expected -3+i",
                    G, Complex(-3, 1));
}

// Regression: proportional large rows must give determinant zero, not ~47.85.
void testLargeSingularMatrix() {
    Matrix M(2, 2);
    M.set(0, 0, Complex(7000, 0));
    M.set(0, 1, Complex(11000, 0));
    M.set(1, 0, Complex(49000, 0));
    M.set(1, 1, Complex(77000, 0));
    testDeterminant("Large singular matrix expected 0", M, Complex(0, 0));
}

// Regression: 5e-6 is a valid pivot here; determinant must be 10.
void testSmallValidPivot() {
    Matrix M(2, 2);
    M.set(0, 0, Complex(2000000, 0));
    M.set(0, 1, Complex(0, 0));
    M.set(1, 0, Complex(0, 0));
    M.set(1, 1, Complex(0.000005f, 0));
    testDeterminant("Small valid pivot expected 10", M, Complex(10, 0));
}

void testInvalidDimensions() {
    Matrix A(2, 2), B(2, 1);

    Matrix addResult = A + B;
    checkTest("Invalid addition returns invalid Matrix", !addResult.isValid());

    Matrix subResult = A - B;
    checkTest("Invalid subtraction returns invalid Matrix", !subResult.isValid());

    Complex det = B.getDeterminant();
    checkTest("Non-square determinant returns invalid Complex",
              det.magnitude() < 0);
}

int main() {
    cout << "========================================\n";
    cout << " ADDITION, SUBTRACTION & DETERMINANT TESTS\n";
    cout << "========================================\n";

    // Each group returns before the next starts, reducing peak stack use.
    testRealAdditionAndSubtraction();
    testComplexAdditionAndSubtraction();

    testBasicDeterminants();
    testSingularDeterminant();
    testRowSwapDeterminant();
    testThreeByThreeDeterminant();
    testComplexDeterminant();

    // New regression tests from the review feedback.
    testLargeSingularMatrix();
    testSmallValidPivot();

    testInvalidDimensions();

    cout << "\n========================================\n";
    cout << "TEST SUMMARY\n";
    cout << "Passed: " << passedTests << " / " << totalTests << '\n';
    cout << "Failed: " << totalTests - passedTests << " / " << totalTests << '\n';

    if (passedTests == totalTests)
        cout << "ALL TESTS PASSED!\n";
    else
        cout << "SOME TESTS FAILED. Check the results above.\n";

    cout << "========================================\n";
    return (passedTests == totalTests) ? 0 : 1;
}
