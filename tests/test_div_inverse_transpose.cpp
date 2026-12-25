// ===================================================================
// Tests for: transpose(), getInverse(), and operator/
// Implemented in: matrix.cpp (Hassan's part)
//
// How to compile and run (from the project root folder):
//   g++ -std=c++17 tests/test_div_inverse_transpose.cpp matrix.cpp complex.cpp "-Wl,--stack,268435456" -o test_div_inverse_transpose
//   ./test_div_inverse_transpose
//
// Note about "--stack,268435456":
//   Every Matrix has a 100x100 Complex array inside it (~120 KB).
//   Because this test file creates many Matrix variables, we give the
//   program extra stack memory so it does not overflow.
//   The normal main program does not need this flag.
//
// Note about how matrices are created here:
//   We fill matrices using set() instead of Matrix("[1 2;3 4]"),
//   so these tests only test transpose(), getInverse(), and operator/
//   without being affected by the string parser.
//   (Tests that multiply matrices use teammate's operator* to verify
//    identities like A * inv(A) == I and (A * B) / B == A.)
// ===================================================================

#include <chrono>   // For measuring how fast the 100x100 inverse runs
#include <cmath>    // For fabs() (absolute value of float numbers)
#include <iostream> // For printing PASS / FAIL results
#include <string>
#include <vector>

#include "../matrix.hpp"

using namespace std;

// Global counters for the final summary
int passed = 0;
int failed = 0;

// Prints [PASS] or [FAIL] for one test and updates the counters.
void check(bool condition, const string &testName) {
    if (condition) {
        passed++;
        cout << "  [PASS] " << testName << endl;
    } else {
        failed++;
        cout << "  [FAIL] " << testName << endl;
    }
}

// Compares two float numbers with a small allowed rounding error.
// (Float math is not 100% exact, e.g. 0.000001 instead of 0.)
bool approxEqual(float a, float b, float eps = 1e-3f) {
    return fabs(a - b) <= eps * (1.0f + fabs(b));
}

// Builds a Matrix from a 2D list of normal (real) numbers.
// The imaginary part of every number is set to 0.
Matrix makeReal(const vector<vector<float>> &values) {
    int rows = values.size();
    int cols = values[0].size();
    Matrix m(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            m.set(i, j, Complex(values[i][j], 0));
        }
    }
    return m;
}

// Builds an n x n Identity matrix (1 on the diagonal, 0 everywhere else).
Matrix makeIdentity(int n) {
    Matrix m(n, n);
    for (int i = 0; i < n; i++) {
        m.set(i, i, Complex(1, 0));
    }
    return m;
}

// Checks if two matrices are valid, have the same size, and have
// matching real and imaginary parts at every cell (with small tolerance).
bool matricesEqual(const Matrix &a, const Matrix &b, float eps = 1e-3f) {
    if (!a.isValid() || !b.isValid()) {
        return false;
    }
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) {
        return false;
    }
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            bool realOk = approxEqual(a.get(i, j).getReal(), b.get(i, j).getReal(), eps);
            bool imgOk = approxEqual(a.get(i, j).getImg(), b.get(i, j).getImg(), eps);
            if (!realOk || !imgOk) {
                return false;
            }
        }
    }
    return true;
}

// Checks if a function correctly returned the project's ERROR matrix (-1, -1).
bool isError(const Matrix &m) {
    return !m.isValid() && m.getRows() == -1 && m.getCols() == -1;
}

// Simple fixed-seed random number generator producing values between -1 and 1.
// Using a fixed seed means the tests produce the exact same matrix every run.
unsigned int randomSeed = 12345;
float nextRandom() {
    randomSeed = randomSeed * 1103515245u + 12345u;
    return ((randomSeed >> 8) % 20001) / 10000.0f - 1.0f;
}

// Builds an n x n matrix guaranteed to have an inverse
// by making the diagonal numbers much larger than the other numbers.
// If complexValues is true, the imaginary parts are also non-zero.
Matrix makeRandomInvertible(int n, bool complexValues) {
    Matrix m(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            float re = nextRandom();
            float im = complexValues ? nextRandom() : 0.0f;
            if (i == j) {
                re += n; // Make diagonal big so inverse always exists
            }
            m.set(i, j, Complex(re, im));
        }
    }
    return m;
}

// ===================================================================
// Part 1: Tests for transpose()
// Checks flipping rows into columns, special sizes, complex values,
// invalid inputs, and that the original matrix is never modified.
// ===================================================================
void testTranspose() {
    cout << "\n=== transpose() ===" << endl;

    // 1) Rectangular matrix: 2x3 should become 3x2
    Matrix a = makeReal({{1, 2, 3}, {4, 5, 6}});
    Matrix expectedA = makeReal({{1, 4}, {2, 5}, {3, 6}});
    check(matricesEqual(a.transpose(), expectedA),
          "2x3 becomes 3x2 with correct values");

    // 2) Square 3x3 matrix: rows become columns
    Matrix b = makeReal({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
    Matrix expectedB = makeReal({{1, 4, 7}, {2, 5, 8}, {3, 6, 9}});
    check(matricesEqual(b.transpose(), expectedB),
          "3x3 square matrix");

    // 3) Single element 1x1 matrix: should stay unchanged
    Matrix c = makeReal({{7}});
    check(matricesEqual(c.transpose(), c),
          "1x1 stays the same");

    // 4) Single row (1x4) should become a single column (4x1)
    Matrix d = makeReal({{1, 2, 3, 4}});
    Matrix expectedD = makeReal({{1}, {2}, {3}, {4}});
    check(matricesEqual(d.transpose(), expectedD),
          "1x4 row becomes 4x1 column");

    // 5) Complex matrix: elements move to (j, i) WITHOUT changing the sign of i
    //    (normal transpose, not conjugate transpose)
    Matrix e(2, 2);
    e.set(0, 0, Complex(1, 2));
    e.set(0, 1, Complex(3, -4));
    e.set(1, 0, Complex(0, 5));
    e.set(1, 1, Complex(-6, 0));

    Matrix expectedE(2, 2);
    expectedE.set(0, 0, Complex(1, 2));
    expectedE.set(0, 1, Complex(0, 5));
    expectedE.set(1, 0, Complex(3, -4));
    expectedE.set(1, 1, Complex(-6, 0));
    check(matricesEqual(e.transpose(), expectedE),
          "complex values keep their imaginary part");

    // 6) Transposing twice should bring back the exact original matrix
    check(matricesEqual(a.transpose().transpose(), a),
          "transpose(transpose(A)) == A");

    // 7) Calling transpose() must NOT modify the original matrix a
    Matrix before = a;
    a.transpose();
    check(matricesEqual(a, before),
          "original matrix is not modified");

    // 8) Invalid matrix (-1, -1) should return ERROR
    Matrix invalid;
    check(isError(invalid.transpose()),
          "invalid matrix gives ERROR");

    // 9) Maximum allowed size (100x100): check dimensions and swapped positions
    Matrix big = makeRandomInvertible(100, false);
    Matrix bigT = big.transpose();
    bool sizeOk = (bigT.getRows() == 100 && bigT.getCols() == 100);
    bool cellOk = approxEqual(bigT.get(10, 90).getReal(), big.get(90, 10).getReal());
    check(sizeOk && cellOk,
          "100x100 matrix");
}

// ===================================================================
// Part 2: Tests for getInverse()
// Checks normal inverses, row swapping (when 0 is on the diagonal),
// singular matrices (no inverse -> ERROR), wrong shapes, complex
// numbers, and speed on a large 100x100 matrix.
// ===================================================================
void testInverse() {
    cout << "\n=== getInverse() ===" << endl;

    // 1) Simple 2x2 with a known exact inverse
    Matrix a = makeReal({{1, 2}, {3, 4}});
    Matrix expectedA = makeReal({{-2, 1}, {1.5f, -0.5f}});
    check(matricesEqual(a.getInverse(), expectedA),
          "2x2 [1 2;3 4]");

    // 2) 3x3 with a 0 at (0, 0): tests row swap on the very first step
    Matrix b = makeReal({{0, 2, 4}, {1, 1, 1}, {0, 1, 3}});
    Matrix expectedB = makeReal({{-1, 1, 1}, {1.5f, 0, -2}, {-0.5f, 0, 1}});
    check(matricesEqual(b.getInverse(), expectedB),
          "3x3 with zero at (0,0) -> row swap");

    // 3) 3x3 where (0, 0) is NOT zero, but a zero appears on the diagonal
    //    at step 2 after row elimination (verifies mid-algorithm row swap)
    Matrix c = makeReal({{1, 2, 3}, {2, 4, 7}, {1, 3, 2}});
    check(matricesEqual(c * c.getInverse(), makeIdentity(3)),
          "3x3 that needs a swap at step 2: A * inv(A) == I");

    // 4) 3x3 where row 0 AND row 1 both have 0 in column 0,
    //    so row 0 must swap with row 2 (not row 1!)
    Matrix d = makeReal({{0, 1, 0}, {0, 0, 1}, {1, 0, 0}});
    check(matricesEqual(d * d.getInverse(), makeIdentity(3)),
          "swap with a row further down");

    // 5) Inverse of the Identity matrix is itself
    check(matricesEqual(makeIdentity(4).getInverse(), makeIdentity(4)),
          "inverse of I is I");

    // 6) 1x1 matrices: [4] -> [0.25], and [0] has no inverse -> ERROR
    check(matricesEqual(makeReal({{4}}).getInverse(), makeReal({{0.25f}})),
          "1x1 [4] -> [0.25]");
    check(isError(makeReal({{0}}).getInverse()),
          "1x1 [0] -> ERROR");

    // 7) Singular matrices (determinant = 0, no inverse exists) -> must return ERROR
    check(isError(makeReal({{1, 2}, {2, 4}}).getInverse()),
          "singular 2x2 [1 2;2 4] -> ERROR");
    check(isError(makeReal({{3, 7}, {27, 63}}).getInverse()),
          "singular 2x2 [3 7;27 63] (rounding trap) -> ERROR");
    check(isError(makeReal({{300000, 700000}, {2700000, 6300000}}).getInverse()),
          "singular 2x2 large scale [300000 700000;2700000 6300000] -> ERROR");
    Matrix singularComplex(2, 2);
    singularComplex.set(0, 0, Complex(3, 3));
    singularComplex.set(0, 1, Complex(7, 7));
    singularComplex.set(1, 0, Complex(27, 27));
    singularComplex.set(1, 1, Complex(63, 63));
    check(isError(singularComplex.getInverse()),
          "singular complex 2x2 -> ERROR");
    check(isError(makeReal({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}).getInverse()),
          "singular 3x3 [1 2 3;4 5 6;7 8 9] -> ERROR");
    check(isError(makeReal({{0, 1}, {0, 2}}).getInverse()),
          "whole column is zero -> ERROR");
    check(isError(makeReal({{1, 2}, {0, 0}}).getInverse()),
          "last row is zero -> ERROR");

    // 7b) Row scaling & partial pivoting edge cases (all valid!)
    Matrix smallPivot = makeReal({{0.0001f, 1.0f}, {1.0f, 1.0f}});
    check(matricesEqual(smallPivot * smallPivot.getInverse(), makeIdentity(2)),
          "tiny diagonal pivot [0.0001 1;1 1] needs partial pivoting");
    Matrix wideScale = makeReal({{10000.0f, 0.0f}, {0.0f, 0.01f}});
    check(matricesEqual(wideScale.getInverse(),
                        makeReal({{0.0001f, 0.0f}, {0.0f, 100.0f}})),
          "wide scale [10000 0;0 0.01] succeeds via row scaling");
    Matrix widerScale = makeReal({{1000000.0f, 0.0f}, {0.0f, 1.0f}});
    check(matricesEqual(widerScale.getInverse(),
                        makeReal({{1e-6f, 0.0f}, {0.0f, 1.0f}})),
          "wider scale [1000000 0;0 1] succeeds via row scaling");
    Matrix tinyValid = makeReal({{0.0000005f, 0.0f}, {0.0f, 0.0000005f}});
    check(matricesEqual(tinyValid.getInverse(),
                        makeReal({{2000000.0f, 0.0f}, {0.0f, 2000000.0f}})),
          "tiny valid [0.0000005 0;0 0.0000005] succeeds via row scaling");
    Matrix tinyDet(20, 20);
    Matrix tinyDetExpected(20, 20);
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            tinyDet.set(i, j, Complex(i == j ? 0.5f : 0.0f, 0.0f));
            tinyDetExpected.set(i, j, Complex(i == j ? 2.0f : 0.0f, 0.0f));
        }
    }
    check(matricesEqual(tinyDet.getInverse(), tinyDetExpected),
          "20x20 0.5*I (det < 1e-6, still valid!) -> 2*I");

    // 8) Wrong shapes / invalid inputs -> must return ERROR
    check(isError(makeReal({{1, 2, 3}, {4, 5, 6}}).getInverse()),
          "non-square 2x3 -> ERROR");
    Matrix invalid;
    check(isError(invalid.getInverse()),
          "invalid matrix -> ERROR");
    check(isError(Matrix(0, 0).getInverse()),
          "0x0 matrix -> ERROR");

    // 9) Complex 2x2 matrix: verify A * inv(A) == I
    Matrix e(2, 2);
    e.set(0, 0, Complex(1, 1));
    e.set(0, 1, Complex(2, 0));
    e.set(1, 0, Complex(3, 0));
    e.set(1, 1, Complex(4, -1));
    check(matricesEqual(e * e.getInverse(), makeIdentity(2)),
          "complex 2x2: A * inv(A) == I");

    // 10) Diagonal matrix with negative and fractional values
    Matrix f = makeReal({{2, 0, 0}, {0, -4, 0}, {0, 0, 0.5f}});
    Matrix expectedF = makeReal({{0.5f, 0, 0}, {0, -0.25f, 0}, {0, 0, 2}});
    check(matricesEqual(f.getInverse(), expectedF),
          "diagonal matrix with negative/fraction values");

    // 11) Calling getInverse() must NOT modify the original matrix b
    Matrix before = b;
    b.getInverse();
    check(matricesEqual(b, before),
          "original matrix is not modified");

    // 12) Taking the inverse twice should return the original matrix
    check(matricesEqual(a.getInverse().getInverse(), a),
          "inv(inv(A)) == A");

    // 13) Larger 12x12 complex matrix (also tests past the 11x11 cofactor limit!)
    Matrix g = makeRandomInvertible(12, true);
    check(matricesEqual(g * g.getInverse(), makeIdentity(12)),
          "12x12 complex: A * inv(A) == I");

    // 14) Maximum size 100x100: check correctness AND that it finishes under 2 seconds
    Matrix h = makeRandomInvertible(100, false);
    auto start = chrono::steady_clock::now();
    Matrix hInv = h.getInverse();
    auto ms = chrono::duration_cast<chrono::milliseconds>(
                  chrono::steady_clock::now() - start)
                  .count();
    check(matricesEqual(h * hInv, makeIdentity(100)),
          "100x100: A * inv(A) == I");
    check(ms < 2000,
          "100x100 finishes quickly (" + to_string(ms) + " ms)");
}

// ===================================================================
// Part 3: Tests for operator/   (A / B = A * inv(B))
// Checks known division, identities, rectangular A / square B,
// complex division, error cases, and a large 50x50 matrix.
// ===================================================================
void testDivision() {
    cout << "\n=== operator/ ===" << endl;

    // 1) Simple division with a known exact answer
    Matrix a = makeReal({{2, 4}, {6, 8}});
    Matrix b = makeReal({{2, 0}, {0, 4}});
    check(matricesEqual(a / b, makeReal({{1, 1}, {3, 2}})),
          "[2 4;6 8] / [2 0;0 4] = [1 1;3 2]");

    // 2) Dividing any matrix by Identity gives the same matrix back
    Matrix c = makeReal({{1, 2}, {3, 4}});
    check(matricesEqual(c / makeIdentity(2), c),
          "A / I == A");

    // 3) Dividing an invertible matrix by itself gives Identity
    check(matricesEqual(c / c, makeIdentity(2)),
          "A / A == I");

    // 4) Multiply by B then divide by B should return A
    Matrix d = makeReal({{1, -2, 3}, {0, 4, 5}, {2, 1, 0}});
    Matrix e = makeReal({{0, 2, 4}, {1, 1, 1}, {0, 1, 3}});
    check(matricesEqual((d * e) / e, d),
          "(A * B) / B == A");

    // 5) Left matrix A does NOT need to be square (2x3 / 3x3 is valid -> 2x3)
    Matrix f = makeReal({{1, 2, 3}, {4, 5, 6}});
    Matrix result = f / e;
    bool shapeOk = (result.isValid() && result.getRows() == 2 && result.getCols() == 3);
    check(shapeOk && matricesEqual(result * e, f),
          "2x3 / 3x3 gives a valid 2x3");

    // 6) Complex division: (A * B) / B == A
    Matrix g(2, 2);
    g.set(0, 0, Complex(1, 2));
    g.set(0, 1, Complex(0, -1));
    g.set(1, 0, Complex(3, 0));
    g.set(1, 1, Complex(2, 2));

    Matrix h(2, 2);
    h.set(0, 0, Complex(1, 1));
    h.set(0, 1, Complex(2, 0));
    h.set(1, 0, Complex(3, 0));
    h.set(1, 1, Complex(4, -1));
    check(matricesEqual((g * h) / h, g),
          "complex: (A * B) / B == A");

    // 7) Error cases -> all must return ERROR (-1, -1)
    check(isError(c / makeReal({{1, 2}, {2, 4}})),
          "divide by singular matrix -> ERROR");
    check(isError(c / makeReal({{3, 7}, {27, 63}})),
          "divide by [3 7;27 63] (rounding trap) -> ERROR");
    Matrix wideDiv = makeReal({{1000000.0f, 0.0f}, {0.0f, 1.0f}});
    check(matricesEqual(wideDiv / wideDiv, makeIdentity(2)),
          "wide scale [1000000 0;0 1] / itself == I");
    check(isError(c / makeReal({{1, 2, 3}, {4, 5, 6}})),
          "divide by non-square matrix -> ERROR");
    check(isError(c / makeIdentity(3)),
          "size mismatch 2x2 / 3x3 -> ERROR");
    Matrix invalid;
    check(isError(invalid / c),
          "invalid left matrix -> ERROR");
    check(isError(c / invalid),
          "invalid right matrix -> ERROR");

    // 8) Calling a / b must NOT modify a or b
    Matrix aBefore = a;
    Matrix bBefore = b;
    Matrix ignored = a / b;
    (void)ignored; // Silence unused-variable warning
    check(matricesEqual(a, aBefore) && matricesEqual(b, bBefore),
          "original matrices are not modified");

    // 9) Large 50x50 matrix test
    Matrix big = makeRandomInvertible(50, false);
    Matrix other = makeRandomInvertible(50, false);
    check(matricesEqual((big * other) / other, big),
          "50x50: (A * B) / B == A");
}

int main() {
    testTranspose();
    testInverse();
    testDivision();

    cout << "\n==============================" << endl;
    cout << "Passed: " << passed << "   Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
