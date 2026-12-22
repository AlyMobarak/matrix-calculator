#include <iostream>
#include <string>

#include "../matrix.hpp"

namespace {
int failures = 0;

void check(bool condition, const std::string &message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}

void checkInvalid(const Matrix &matrix, const std::string &message) {
    check(!matrix.isValid(), message + ": should be invalid");
    check(matrix.getStringRepresentation() == "ERROR",
          message + ": should have ERROR representation");
}

void testConstructorsAndDimensions() {
    const Matrix defaultMatrix;
    checkInvalid(defaultMatrix, "default constructor");
    check(defaultMatrix.getRows() == -1, "default row count");
    check(defaultMatrix.getCols() == -1, "default column count");

    const Matrix negativeRows(-1, 2);
    checkInvalid(negativeRows, "negative row count");
    const Matrix negativeColumns(2, -1);
    checkInvalid(negativeColumns, "negative column count");

    const Matrix matrix(2, 3);
    check(matrix.isValid(), "positive dimensions produce a valid matrix");
    check(matrix.getRows() == 2, "dimension constructor row count");
    check(matrix.getCols() == 3, "dimension constructor column count");

    const Matrix maximumSize(100, 100);
    check(maximumSize.isValid(), "100 by 100 matrix is valid");
    check(maximumSize.getRows() == 100, "maximum-size row count");
    check(maximumSize.getCols() == 100, "maximum-size column count");
}

void testGetSetAndStringRepresentation() {
    Matrix matrix(2, 3);
    check(matrix.getStringRepresentation() == "[0 0 0;0 0 0]",
          "new matrix string representation");

    matrix.set(0, 0, Complex(12.0f, 0.0f));
    matrix.set(1, 2, Complex(-3.0f, 0.0f));
    check(matrix.get(0, 0).getReal() == 12.0f,
          "get returns the value previously set at the first element");
    check(matrix.get(1, 2).getReal() == -3.0f,
          "get returns the value previously set at the last element");
    check(matrix.getStringRepresentation() == "[12 0 0;0 0 -3]",
          "set values appear in the correct positions in the representation");

    matrix.set(0, 0, Complex(5.0f, 0.0f));
    check(matrix.get(0, 0).getReal() == 5.0f,
          "set replaces the previous element");

    Matrix maximumSize(100, 100);
    maximumSize.set(99, 99, Complex(9.0f, 0.0f));
    check(maximumSize.get(99, 99).getReal() == 9.0f,
          "get and set work at the final in-bounds element");
}

void testInvalidStringInputs() {
    checkInvalid(Matrix("not a matrix"),
                 "string input without an opening bracket");
    checkInvalid(Matrix("["),
                 "string input without matrix elements");

    const Matrix validValues("[1 -2.5;3+4i 1-i]");
    check(validValues.isValid(),
          "string constructor accepts real and complex numeric tokens");

    checkInvalid(Matrix("[abc]"), "non-numeric token");
    checkInvalid(Matrix("[1+2]"), "missing imaginary unit");
    checkInvalid(Matrix("[1++2i]"), "repeated sign in complex token");
    checkInvalid(Matrix("[2ii]"), "repeated imaginary unit");
}
} // namespace

int main() {
    testConstructorsAndDimensions();
    testGetSetAndStringRepresentation();
    testInvalidStringInputs();

    if (failures != 0) {
        std::cerr << failures << " Matrix test(s) failed\n";
        return 1;
    }
    std::cout << "All implemented non-arithmetic Matrix tests passed\n";
    return 0;
}
