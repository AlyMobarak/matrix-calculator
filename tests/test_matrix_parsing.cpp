#include <iostream>
#include <string>

#include "../matrix.hpp"

namespace {
int checks = 0;
int failures = 0;

void check(bool condition, const std::string &message) {
    ++checks;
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

void testBounds() {
    checkInvalid(Matrix(0, 0), "empty dimensions");
    checkInvalid(Matrix(0, 1), "zero rows");
    checkInvalid(Matrix(1, 0), "zero columns");
    checkInvalid(Matrix(101, 100), "too many rows");
    checkInvalid(Matrix(100, 101), "too many columns");
    checkInvalid(Matrix(101, 101), "both dimensions too large");

    Matrix matrix("[1 2 3;4 5 6]");
    const int indices[][2] = {{-1, 0}, {0, -1}, {2, 0}, {0, 3},
                              {99, 99}, {100, 0}, {0, 100}};
    for (const auto &index : indices) {
        int r = index[0], c = index[1];
        const std::string position =
            "(" + std::to_string(r) + ", " + std::to_string(c) + ")";
        matrix.set(r, c, Complex(42, 0));
        check(matrix.get(r, c).magnitude() < 0, "invalid get at " + position);
        check(matrix.getStringRepresentation() == "[1 2 3;4 5 6]",
              "invalid set leaves matrix unchanged at " + position);
    }
}

void testValidStringInputs() {
    const Matrix matrix(" \t[ 1    -2.5\t i ;  -i  3+4i  1-i ] \r\n");
    check(matrix.isValid(), "mixed values with whitespace");
    check(matrix.getRows() == 2 && matrix.getCols() == 3,
          "parsed rectangular dimensions");

    const float real[2][3] = {{1, -2.5f, 0}, {0, 3, 1}};
    const float imag[2][3] = {{0, 0, 1}, {-1, 4, -1}};
    for (int r = 0; r < 2; ++r) {
        for (int c = 0; c < 3; ++c) {
            const Complex value = matrix.get(r, c);
            check(value.magnitude() >= 0 && value.getReal() == real[r][c] &&
                      value.getImg() == imag[r][c],
                  "parsed value at " + std::to_string(r) + "," + std::to_string(c));
        }
    }
    check(matrix.getStringRepresentation() == "[1 -2.5 1i;-1i 3+4i 1-1i]",
          "canonical spacing and signs");

    for (const std::string input : {"[0]", "[1 2 3]", "[1;2;3]"}) {
        check(Matrix(input).getStringRepresentation() == input,
              "round trip " + input);
    }
}

std::string grid(int rows, int cols) {
    std::string input = "[";
    for (int r = 0; r < rows; ++r) {
        if (r > 0)
            input += ';';
        for (int c = 0; c < cols; ++c) {
            if (c > 0)
                input += ' ';
            input += std::to_string(r * cols + c);
        }
    }
    return input + "]";
}

void testStringSizeLimits() {
    const std::string input = grid(100, 100);
    const Matrix maximum(input);
    check(maximum.isValid() && maximum.getRows() == 100 && maximum.getCols() == 100,
          "parse maximum dimensions");
    check(maximum.getStringRepresentation() == input, "all 10000 values survive parsing");
    checkInvalid(Matrix(grid(101, 100)), "101 rows in string");
    checkInvalid(Matrix(grid(100, 101)), "101 columns in string");
}

void testInvalidStringInputs() {
    for (const std::string input : {
             "", "   ", "not a matrix", "[", "[]", "[ ]", "[1", "1]",
             "[1 2;3]", "[1;2 3]", "[1 2;]", "[;1 2]", "[1;;2]", "[1; ;2]",
             "[[1 2]]", "[1 2]]", "[1,2]", "[1 2]abc", "[1 2;3 abc]", "[2i3]"}) {
        checkInvalid(Matrix(input), "reject '" + input + "'");
    }
    checkInvalid(Matrix("[abc]"), "non-numeric token");
    checkInvalid(Matrix("[1+2]"), "missing imaginary unit");
    checkInvalid(Matrix("[1++2i]"), "repeated sign in complex token");
    checkInvalid(Matrix("[2ii]"), "repeated imaginary unit");
}
} // namespace

int main() {
    testConstructorsAndDimensions();
    testGetSetAndStringRepresentation();
    testBounds();
    testValidStringInputs();
    testStringSizeLimits();
    testInvalidStringInputs();

    if (failures != 0) {
        std::cerr << failures << " of " << checks << " matrix checks failed\n";
        return 1;
    }
    std::cout << checks << " matrix checks passed\n";
    return 0;
}
