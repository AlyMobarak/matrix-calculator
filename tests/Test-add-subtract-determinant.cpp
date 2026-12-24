#include <iostream>
#include "matrix.hpp"
#include "complex.hpp"

using namespace std;

// Prints a test title and the resulting matrix.
void printMatrixTest(const string& title, const Matrix& result) {
    cout << "\n" << title << "\n";
    cout << result.getStringRepresentation() << "\n";
}

// Prints a determinant test.
void printDeterminantTest(const string& title, const Matrix& matrix) {
    cout << "\n" << title << "\n";
    Complex det = matrix.getDeterminant();
    cout << "Determinant: " << det.getStringRepresentation() << "\n";
}

int main() {

    // Test matrices:
    //
    // A = | 1  2 |
    //     | 3  4 |
    //
    // B = | 5  6 |
    //     | 7  8 |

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

    cout << "========== MATRIX TESTS ==========\n";

    cout << "\nMatrix A:\n" << A.getStringRepresentation() << "\n";
    cout << "\nMatrix B:\n" << B.getStringRepresentation() << "\n";

    // Addition:
    // Expected result = |  6   8 |
    //                   | 10  12 |
    Matrix addition = A + B;
    printMatrixTest("TEST 1: A + B (Expected: [[6, 8], [10, 12]])",
                    addition);

    // Subtraction:
    // Expected result = | -4  -4 |
    //                   | -4  -4 |
    Matrix subtraction = A - B;
    printMatrixTest("TEST 2: A - B (Expected: [[-4, -4], [-4, -4]])",
                    subtraction);

    // Determinant of A:
    // det(A) = (1 * 4) - (2 * 3) = -2
    printDeterminantTest("TEST 3: det(A) (Expected: -2)", A);

    // Determinant of B:
    // det(B) = (5 * 8) - (6 * 7) = -2
    printDeterminantTest("TEST 4: det(B) (Expected: -2)", B);

    // A singular matrix has determinant zero.
    //
    // C = | 1  2 |
    //     | 2  4 |
    Matrix C(2, 2);
    C.set(0, 0, Complex(1, 0));
    C.set(0, 1, Complex(2, 0));
    C.set(1, 0, Complex(2, 0));
    C.set(1, 1, Complex(4, 0));

    printDeterminantTest("TEST 5: det(C), singular matrix (Expected: 0)", C);

    // A matrix that requires a row swap:
    //
    // D = | 0  1 |
    //     | 2  3 |
    // det(D) = -2
    Matrix D(2, 2);
    D.set(0, 0, Complex(0, 0));
    D.set(0, 1, Complex(1, 0));
    D.set(1, 0, Complex(2, 0));
    D.set(1, 1, Complex(3, 0));

    printDeterminantTest("TEST 6: det(D), requires row swap (Expected: -2)", D);

    // Test invalid dimensions for addition/subtraction:
    // E is 2x2 and F is 2x1, so these operations should return an invalid Matrix.
    Matrix E(2, 2);
    Matrix F(2, 1);

    cout << "\nTEST 7: E + F (Expected: invalid matrix/error)\n";
    cout << (E + F).getStringRepresentation() << "\n";

    cout << "\nTEST 8: E - F (Expected: invalid matrix/error)\n";
    cout << (E - F).getStringRepresentation() << "\n";

    // Determinant of a non-square matrix should return invalid Complex.
    cout << "\nTEST 9: Determinant of a non-square matrix (Expected: error)\n";
    cout << F.getDeterminant().getStringRepresentation() << "\n";

    cout << "\n========== TESTS FINISHED ==========\n";

    return 0;
}
