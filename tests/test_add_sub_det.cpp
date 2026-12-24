#include <iostream>
#include <cmath>
#include "../matrix.hpp"
#include "../complex.hpp"

using namespace std;

const float EPSILON = 1e-4f;

int totalTests = 0;
int passedTests = 0;

// Compare two Complex numbers using the magnitude of their difference.
// This avoids needing an overloaded == operator.
bool complexEquals(const Complex& actual, const Complex& expected) {
    // A negative magnitude is the project's invalid Complex marker.
    if (actual.magnitude() < 0 || expected.magnitude() < 0) {
        return false;
    }

    return (actual - expected).magnitude() < EPSILON;
}

// Print PASS or FAIL and update the test counters.
void checkTest(const string& testName, bool passed) {
    totalTests++;

    if (passed) {
        passedTests++;
        cout << "[PASS] " << testName << '\n';
    } else {
        cout << "[FAIL] " << testName << '\n';
    }
}

// Compare two matrices element by element.
bool matricesEqual(const Matrix& actual, const Matrix& expected) {
    if (!actual.isValid() || !expected.isValid()) {
        return false;
    }

    if (actual.getRows() != expected.getRows() ||
        actual.getCols() != expected.getCols()) {
        return false;
    }

    for (int r = 0; r < actual.getRows(); r++) {
        for (int c = 0; c < actual.getCols(); c++) {
            if (!complexEquals(actual.get(r, c), expected.get(r, c))) {
                return false;
            }
        }
    }

    return true;
}

// Helper function to print a matrix.
void printMatrix(const string& name, const Matrix& matrix) {
    cout << "\n" << name << ":\n";
    cout << matrix.getStringRepresentation() << '\n';
}

// Helper function to test a determinant against an expected Complex value.
void testDeterminant(
    const string& testName,
    const Matrix& matrix,
    const Complex& expected
) {
    Complex actual = matrix.getDeterminant();

    cout << "\n" << testName << '\n';
    cout << "Expected: " << expected.getStringRepresentation() << '\n';
    cout << "Actual:   " << actual.getStringRepresentation() << '\n';

    checkTest(testName, complexEquals(actual, expected));
}

int main() {

    cout << "========================================\n";
    cout << " ADDITION, SUBTRACTION & DETERMINANT TESTS\n";
    cout << "========================================\n";

    // -------------------------------------------------
    // TEST GROUP 1: Addition and subtraction (2x2)
    //
    // A = | 1  2 |       B = | 5  6 |
    //     | 3  4 |           | 7  8 |
    // -------------------------------------------------

    Matrix A(2, 2);
    A.set(0, 0, Complex(1, 0));
    A.set(0, 1, Complex(2, 0));
    A.set(1, 0, Complex(3, 0));
    A.set(1, 1, Complex(4, 0));

    Matrix B(2, 2);
    B.set(0, 0, Complex(5, 0));
    B.set(0, 1, Complex(6, 0));
    B.set(1, 0, Complex(7, 0));
    B.set(1, 1, Complex(8, 0));

    Matrix expectedAdd(2, 2);
    expectedAdd.set(0, 0, Complex(6, 0));
    expectedAdd.set(0, 1, Complex(8, 0));
    expectedAdd.set(1, 0, Complex(10, 0));
    expectedAdd.set(1, 1, Complex(12, 0));

    Matrix expectedSubtract(2, 2);
    expectedSubtract.set(0, 0, Complex(-4, 0));
    expectedSubtract.set(0, 1, Complex(-4, 0));
    expectedSubtract.set(1, 0, Complex(-4, 0));
    expectedSubtract.set(1, 1, Complex(-4, 0));

    printMatrix("Matrix A", A);
    printMatrix("Matrix B", B);

    Matrix addResult = A + B;
    Matrix subtractResult = A - B;

    printMatrix("A + B", addResult);
    checkTest("2x2 real matrix addition", matricesEqual(addResult, expectedAdd));

    printMatrix("A - B", subtractResult);
    checkTest("2x2 real matrix subtraction",
              matricesEqual(subtractResult, expectedSubtract));


    // -------------------------------------------------
    // TEST GROUP 2: Complex-number addition/subtraction
    //
    // X = | 1+i   2  |    Y = | 2-i   1+i |
    //     | 3     1-i |        | 1     2  |
    // -------------------------------------------------

    Matrix X(2, 2);
    X.set(0, 0, Complex(1, 1));
    X.set(0, 1, Complex(2, 0));
    X.set(1, 0, Complex(3, 0));
    X.set(1, 1, Complex(1, -1));

    Matrix Y(2, 2);
    Y.set(0, 0, Complex(2, -1));
    Y.set(0, 1, Complex(1, 1));
    Y.set(1, 0, Complex(1, 0));
    Y.set(1, 1, Complex(2, 0));

    Matrix expectedComplexAdd(2, 2);
    expectedComplexAdd.set(0, 0, Complex(3, 0));
    expectedComplexAdd.set(0, 1, Complex(3, 1));
    expectedComplexAdd.set(1, 0, Complex(4, 0));
    expectedComplexAdd.set(1, 1, Complex(3, -1));

    Matrix expectedComplexSubtract(2, 2);
    expectedComplexSubtract.set(0, 0, Complex(-1, 2));
    expectedComplexSubtract.set(0, 1, Complex(1, -1));
    expectedComplexSubtract.set(1, 0, Complex(2, 0));
    expectedComplexSubtract.set(1, 1, Complex(-1, -1));

    Matrix complexAddResult = X + Y;
    Matrix complexSubtractResult = X - Y;

    printMatrix("X + Y", complexAddResult);
    checkTest("Complex matrix addition",
              matricesEqual(complexAddResult, expectedComplexAdd));

    printMatrix("X - Y", complexSubtractResult);
    checkTest("Complex matrix subtraction",
              matricesEqual(complexSubtractResult, expectedComplexSubtract));


    // -------------------------------------------------
    // TEST GROUP 3: Determinants
    // -------------------------------------------------

    // det(A) = (1*4) - (2*3) = -2
    testDeterminant("2x2 determinant of A", A, Complex(-2, 0));

    // det(B) = (5*8) - (6*7) = -2
    testDeterminant("2x2 determinant of B", B, Complex(-2, 0));

    // Singular matrix: second row is twice the first row.
    // Its determinant must be zero.
    Matrix C(2, 2);
    C.set(0, 0, Complex(1, 0));
    C.set(0, 1, Complex(2, 0));
    C.set(1, 0, Complex(2, 0));
    C.set(1, 1, Complex(4, 0));

    testDeterminant("Singular 2x2 matrix determinant",
                    C, Complex(0, 0));

    // This matrix requires a row swap in the first column.
    // det(D) = -2.
    Matrix D(2, 2);
    D.set(0, 0, Complex(0, 0));
    D.set(0, 1, Complex(1, 0));
    D.set(1, 0, Complex(2, 0));
    D.set(1, 1, Complex(3, 0));

    testDeterminant("2x2 determinant requiring row swap",
                    D, Complex(-2, 0));

    // 3x3 matrix:
    // | 1  2  3 |
    // | 0  1  4 |
    // | 5  6  0 |
    //
    // Its determinant is 1.
    Matrix E(3, 3);
    E.set(0, 0, Complex(1, 0));
    E.set(0, 1, Complex(2, 0));
    E.set(0, 2, Complex(3, 0));
    E.set(1, 0, Complex(0, 0));
    E.set(1, 1, Complex(1, 0));
    E.set(1, 2, Complex(4, 0));
    E.set(2, 0, Complex(5, 0));
    E.set(2, 1, Complex(6, 0));
    E.set(2, 2, Complex(0, 0));

    testDeterminant("3x3 determinant", E, Complex(1, 0));

    // Complex 2x2 matrix:
    // | 1+i   2   |
    // | 3     2-i |
    //
    // det = (1+i)(2-i) - (2*3) = -3+i.
    Matrix G(2, 2);
    G.set(0, 0, Complex(1, 1));
    G.set(0, 1, Complex(2, 0));
    G.set(1, 0, Complex(3, 0));
    G.set(1, 1, Complex(2, -1));

    testDeterminant("Complex 2x2 determinant",
                    G, Complex(-3, 1));


    // -------------------------------------------------
    // TEST GROUP 4: Invalid dimensions
    // -------------------------------------------------

    Matrix invalidAddA(2, 2);
    Matrix invalidAddB(2, 1);

    Matrix invalidAddResult = invalidAddA + invalidAddB;
    checkTest("Addition with different dimensions returns invalid Matrix",
              !invalidAddResult.isValid());

    Matrix invalidSubtractResult = invalidAddA - invalidAddB;
    checkTest("Subtraction with different dimensions returns invalid Matrix",
              !invalidSubtractResult.isValid());

    // Determinant of a non-square matrix should return invalid Complex.
    Complex invalidDeterminant = invalidAddB.getDeterminant();

    checkTest("Determinant of non-square matrix returns invalid Complex",
              invalidDeterminant.magnitude() < 0);


    // -------------------------------------------------
    // FINAL SUMMARY
    // -------------------------------------------------

    cout << "\n========================================\n";
    cout << "             TEST SUMMARY\n";
    cout << "========================================\n";

    cout << "Passed: " << passedTests << " / " << totalTests << '\n';
    cout << "Failed: " << totalTests - passedTests << " / "
         << totalTests << '\n';

    if (passedTests == totalTests) {
        cout << "\nALL TESTS PASSED!\n";
    } else {
        cout << "\nSOME TESTS FAILED. Check the results above.\n";
    }

    cout << "========================================\n";

    return (passedTests == totalTests) ? 0 : 1;
}
