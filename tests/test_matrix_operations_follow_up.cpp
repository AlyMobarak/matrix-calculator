// Tests for Hassan's functions: transpose(), getInverse(), operator/
//
// Build & run (from the project root):
//   g++ -std=c++17 tests/test_matrix_operations_follow_up.cpp matrix.cpp complex.cpp matrix_operations_follow_up.cpp "-Wl,--stack,268435456" -o test_matrix_operations_follow_up
//   ./test_matrix_operations_follow_up
//
// Why the --stack flag? Every Matrix holds a 100x100 array (~120 KB), and
// this file creates many matrices inside one function, which overflows the
// default stack. The normal program does not need this flag.
//
// Matrices are built with set() on purpose, so these tests only check
// Hassan's functions and do not depend on the string parser.

#include <chrono>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "../matrix.hpp"

using namespace std;

namespace {
int passed = 0;
int failed = 0;

void check(bool condition, const string &name) {
    if (condition) {
        ++passed;
        cout << "  [PASS] " << name << '\n';
    } else {
        ++failed;
        cout << "  [FAIL] " << name << '\n';
    }
}

bool approxEqual(float a, float b, float eps = 1e-3f) {
    return fabs(a - b) <= eps * (1.0f + fabs(b));
}

// Build a matrix from real numbers.
Matrix makeReal(const vector<vector<float>> &values) {
    int r = values.size();
    int c = values[0].size();
    Matrix m(r, c);
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            m.set(i, j, Complex(values[i][j], 0));
    return m;
}

Matrix makeIdentity(int n) {
    Matrix m(n, n);
    for (int i = 0; i < n; i++)
        m.set(i, i, Complex(1, 0));
    return m;
}

bool matricesEqual(const Matrix &a, const Matrix &b, float eps = 1e-3f) {
    if (!a.isValid() || !b.isValid())
        return false;
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols())
        return false;
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            if (!approxEqual(a.get(i, j).getReal(), b.get(i, j).getReal(), eps) ||
                !approxEqual(a.get(i, j).getImg(), b.get(i, j).getImg(), eps))
                return false;
    return true;
}

bool isError(const Matrix &m) {
    return !m.isValid() && m.getRows() == -1 && m.getCols() == -1;
}

// Deterministic pseudo-random numbers in [-1, 1].
unsigned int seed = 12345;
float nextRandom() {
    seed = seed * 1103515245u + 12345u;
    return ((seed >> 8) % 20001) / 10000.0f - 1.0f;
}

// Random matrix with a big diagonal, so it always has an inverse.
Matrix makeRandomInvertible(int n, bool complexValues) {
    Matrix m(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            float re = nextRandom();
            float im = complexValues ? nextRandom() : 0.0f;
            if (i == j)
                re += n; // diagonally dominant
            m.set(i, j, Complex(re, im));
        }
    return m;
}

// ===================================================================
// transpose()
// ===================================================================
void testTranspose() {
    cout << "\n=== transpose() ===\n";

    // 1) Rectangular 2x3 -> 3x2
    Matrix a = makeReal({{1, 2, 3}, {4, 5, 6}});
    Matrix expectedA = makeReal({{1, 4}, {2, 5}, {3, 6}});
    check(matricesEqual(a.transpose(), expectedA), "2x3 becomes 3x2 with correct values");

    // 2) Square 3x3
    Matrix b = makeReal({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
    Matrix expectedB = makeReal({{1, 4, 7}, {2, 5, 8}, {3, 6, 9}});
    check(matricesEqual(b.transpose(), expectedB), "3x3 square matrix");

    // 3) 1x1
    Matrix c = makeReal({{7}});
    check(matricesEqual(c.transpose(), c), "1x1 stays the same");

    // 4) Row vector -> column vector
    Matrix d = makeReal({{1, 2, 3, 4}});
    Matrix expectedD = makeReal({{1}, {2}, {3}, {4}});
    check(matricesEqual(d.transpose(), expectedD), "1x4 row becomes 4x1 column");

    // 5) Complex values are moved, not changed (no conjugate)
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
    check(matricesEqual(e.transpose(), expectedE), "complex values keep their imaginary part");

    // 6) Transpose twice gives the original
    check(matricesEqual(a.transpose().transpose(), a), "transpose(transpose(A)) == A");

    // 7) Original matrix is not changed
    Matrix before = a;
    a.transpose();
    check(matricesEqual(a, before), "original matrix is not modified");

    // 8) Invalid matrix -> ERROR
    check(isError(Matrix().transpose()), "invalid matrix gives ERROR");

    // 9) Maximum size 100x100
    Matrix big = makeRandomInvertible(100, false);
    Matrix bigT = big.transpose();
    check(bigT.getRows() == 100 && bigT.getCols() == 100 &&
              approxEqual(bigT.get(10, 90).getReal(), big.get(90, 10).getReal()),
          "100x100 matrix");
}

// ===================================================================
// getInverse()
// ===================================================================
void testInverse() {
    cout << "\n=== getInverse() ===\n";

    // 1) Simple 2x2
    Matrix a = makeReal({{1, 2}, {3, 4}});
    Matrix expectedA = makeReal({{-2, 1}, {1.5f, -0.5f}});
    check(matricesEqual(a.getInverse(), expectedA), "2x2 [1 2;3 4]");

    // 2) 3x3 that needs a row swap at the first step (walkthrough example)
    Matrix b = makeReal({{0, 2, 4}, {1, 1, 1}, {0, 1, 3}});
    Matrix expectedB = makeReal({{-1, 1, 1}, {1.5f, 0, -2}, {-0.5f, 0, 1}});
    check(matricesEqual(b.getInverse(), expectedB), "3x3 with zero at (0,0) -> row swap");

    // 3) Swap needed in the middle (zero appears on the diagonal after elimination)
    Matrix c = makeReal({{1, 2, 3}, {2, 4, 7}, {1, 3, 2}});
    check(matricesEqual(c * c.getInverse(), makeIdentity(3)), "3x3 that needs a swap at step 2: A * inv(A) == I");

    // 4) Swap with a row that is NOT the next one
    Matrix d = makeReal({{0, 1, 0}, {0, 0, 1}, {1, 0, 0}});
    check(matricesEqual(d * d.getInverse(), makeIdentity(3)), "swap with a row further down");

    // 5) Identity
    check(matricesEqual(makeIdentity(4).getInverse(), makeIdentity(4)), "inverse of I is I");

    // 6) 1x1
    check(matricesEqual(makeReal({{4}}).getInverse(), makeReal({{0.25f}})), "1x1 [4] -> [0.25]");
    check(isError(makeReal({{0}}).getInverse()), "1x1 [0] -> ERROR");

    // 7) Singular matrices -> ERROR
    check(isError(makeReal({{1, 2}, {2, 4}}).getInverse()), "singular 2x2 [1 2;2 4] -> ERROR");
    check(isError(makeReal({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}).getInverse()),
          "singular 3x3 [1 2 3;4 5 6;7 8 9] -> ERROR");
    check(isError(makeReal({{0, 1}, {0, 2}}).getInverse()), "whole column is zero -> ERROR");
    check(isError(makeReal({{1, 2}, {0, 0}}).getInverse()), "last row is zero -> ERROR");

    // 8) Wrong shapes -> ERROR
    check(isError(makeReal({{1, 2, 3}, {4, 5, 6}}).getInverse()), "non-square 2x3 -> ERROR");
    check(isError(Matrix().getInverse()), "invalid matrix -> ERROR");
    check(isError(Matrix(0, 0).getInverse()), "0x0 matrix -> ERROR");

    // 9) Complex matrix
    Matrix e(2, 2);
    e.set(0, 0, Complex(1, 1));
    e.set(0, 1, Complex(2, 0));
    e.set(1, 0, Complex(3, 0));
    e.set(1, 1, Complex(4, -1));
    check(matricesEqual(e * e.getInverse(), makeIdentity(2)), "complex 2x2: A * inv(A) == I");

    // 10) Diagonal with negative and fraction values
    Matrix f = makeReal({{2, 0, 0}, {0, -4, 0}, {0, 0, 0.5f}});
    Matrix expectedF = makeReal({{0.5f, 0, 0}, {0, -0.25f, 0}, {0, 0, 2}});
    check(matricesEqual(f.getInverse(), expectedF), "diagonal matrix with negative/fraction values");

    // 11) Original matrix is not changed
    Matrix before = b;
    b.getInverse();
    check(matricesEqual(b, before), "original matrix is not modified");

    // 12) inverse(inverse(A)) == A
    check(matricesEqual(a.getInverse().getInverse(), a), "inv(inv(A)) == A");

    // 13) Larger random matrices (also checks speed)
    Matrix g = makeRandomInvertible(12, true);
    check(matricesEqual(g * g.getInverse(), makeIdentity(12)), "12x12 complex: A * inv(A) == I");

    Matrix h = makeRandomInvertible(100, false);
    auto start = chrono::steady_clock::now();
    Matrix hInv = h.getInverse();
    auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - start).count();
    check(matricesEqual(h * hInv, makeIdentity(100)), "100x100: A * inv(A) == I");
    check(ms < 2000, "100x100 finishes quickly (" + to_string(ms) + " ms)");
}

// ===================================================================
// operator/
// ===================================================================
void testDivision() {
    cout << "\n=== operator/ ===\n";

    // 1) Known result: [2 4;6 8] / [2 0;0 4] = [1 1;3 2]
    Matrix a = makeReal({{2, 4}, {6, 8}});
    Matrix b = makeReal({{2, 0}, {0, 4}});
    check(matricesEqual(a / b, makeReal({{1, 1}, {3, 2}})), "[2 4;6 8] / [2 0;0 4] = [1 1;3 2]");

    // 2) A / I == A
    Matrix c = makeReal({{1, 2}, {3, 4}});
    check(matricesEqual(c / makeIdentity(2), c), "A / I == A");

    // 3) A / A == I
    check(matricesEqual(c / c, makeIdentity(2)), "A / A == I");

    // 4) (A * B) / B == A
    Matrix d = makeReal({{1, -2, 3}, {0, 4, 5}, {2, 1, 0}});
    Matrix e = makeReal({{0, 2, 4}, {1, 1, 1}, {0, 1, 3}});
    check(matricesEqual((d * e) / e, d), "(A * B) / B == A");

    // 5) Non-square A is allowed: 2x3 / 3x3 -> 2x3
    Matrix f = makeReal({{1, 2, 3}, {4, 5, 6}});
    Matrix result = f / e;
    check(result.isValid() && result.getRows() == 2 && result.getCols() == 3 &&
              matricesEqual(result * e, f),
          "2x3 / 3x3 gives a valid 2x3");

    // 6) Complex division
    Matrix g(2, 2), h(2, 2);
    g.set(0, 0, Complex(1, 2));
    g.set(0, 1, Complex(0, -1));
    g.set(1, 0, Complex(3, 0));
    g.set(1, 1, Complex(2, 2));
    h.set(0, 0, Complex(1, 1));
    h.set(0, 1, Complex(2, 0));
    h.set(1, 0, Complex(3, 0));
    h.set(1, 1, Complex(4, -1));
    check(matricesEqual((g * h) / h, g), "complex: (A * B) / B == A");

    // 7) Errors
    check(isError(c / makeReal({{1, 2}, {2, 4}})), "divide by singular matrix -> ERROR");
    check(isError(c / makeReal({{1, 2, 3}, {4, 5, 6}})), "divide by non-square matrix -> ERROR");
    check(isError(c / makeIdentity(3)), "size mismatch 2x2 / 3x3 -> ERROR");
    check(isError(Matrix() / c), "invalid left matrix -> ERROR");
    check(isError(c / Matrix()), "invalid right matrix -> ERROR");

    // 8) Originals are not changed
    Matrix aBefore = a, bBefore = b;
    Matrix ignored = a / b;
    (void)ignored;
    check(matricesEqual(a, aBefore) && matricesEqual(b, bBefore), "original matrices are not modified");

    // 9) Large 50x50
    Matrix big = makeRandomInvertible(50, false);
    Matrix other = makeRandomInvertible(50, false);
    check(matricesEqual((big * other) / other, big), "50x50: (A * B) / B == A");
}
} // namespace

int main() {
    testTranspose();
    testInverse();
    testDivision();

    cout << "\n==============================\n";
    cout << "Passed: " << passed << "   Failed: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
