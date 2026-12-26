// This is where we define the functions for the Matrix class.
#include "matrix.hpp"
#include "complex.hpp"
#include <cmath>
#include <iostream>

/*
!================ALY'S PART================!
                Matrix Class
*/
Matrix::Matrix() {
    rows = -1;
    cols = -1;
}

Matrix::Matrix(int r, int c) {
    rows = r;
    cols = c;
    if (!isValid())
        return;

    // Zero-initialize
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            matrix[i][j] = Complex(0, 0);
        }
    }
}

Matrix::Matrix(const string &input) {
    rows = -1;
    cols = -1;

    string::size_type i = input.find_first_not_of(" \t\r\n");
    string::size_type end = input.find_last_not_of(" \t\r\n");

    if (i == string::npos || input[i] != '[' || input[end] != ']')
        return; // return with negative rows & cols (invalid input)

    i++;

    int col = 0, row = 0;
    string curr = "";
    for (; i <= end; i++) {
        if (input[i] == '[' || (input[i] == ']' && i != end))
            return; // return with negative rows (double brackets)

        if (input[i] != ' ' && input[i] != '\t' && input[i] != ';' &&
            input[i] != ']') {
            curr += input[i];
        } else {
            if (!curr.empty()) {
                if (col >= 100 || row >= 100)
                    return;

                Complex element(curr);
                if (element.magnitude() < 0)
                    return; // return with negative rows (invalid input)
                matrix[row][col] = element;
                col++; // increment columns after storing
                curr = "";
            }

            if (input[i] == ';' || input[i] == ']') {
                if (col == 0 || (col != cols && cols != -1))
                    return; // return with negative rows (invalid input)
                cols = col;
                col = 0;
                row++;
            }
        }
    }
    rows = row;
}

string Matrix::getStringRepresentation() const {
    if (!isValid())
        return "ERROR";
    string result = "[";
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            string str_rep = matrix[r][c].getStringRepresentation();
            if (str_rep == "ERROR")
                return "ERROR";
            result += str_rep;
            if (c != cols - 1)
                result += ' ';
        }
        if (r != rows - 1)
            result += ';';
    }
    result += ']';
    return result;
}

bool Matrix::isValid() const {
    return cols > 0 && rows > 0 && cols <= 100 && rows <= 100;
}
int Matrix::getRows() const { return rows; }
int Matrix::getCols() const { return cols; }
Complex Matrix::get(int i, int j) const {
    if (!isValid() || i < 0 || i >= rows || j < 0 || j >= cols)
        return Complex();
    return matrix[i][j];
}
void Matrix::set(int i, int j, const Complex &element) {
    if (!isValid() || i < 0 || i >= rows || j < 0 || j >= cols)
        return;
    matrix[i][j] = element;
}

/*
!================ABDALLAH'S PART================!
            Multiplication & Power
*/
Matrix Matrix::operator*(const Matrix &other) const {
    // check that both matrix are valid and columns of first equal rows of
    // second
    if (!isValid() || !other.isValid() || cols != other.rows) {
        return Matrix(); // rows = -1, cols = -1 -> prints "ERROR"
    }
    Matrix result(rows, other.cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.cols; j++) {
            Complex sum(0.0f, 0.0f);
            for (int k = 0; k < cols; k++) {
                sum = sum + (matrix[i][k] * other.matrix[k][j]);
            }
            result.matrix[i][j] = sum;
        }
    }
    return result;
}

Matrix Matrix::operator^(const int &n) const {
    // check matrix is valid, square, and power is positive
    if (!isValid() || rows != cols || n <= 0) {
        return Matrix(); // prints "ERROR"
    }

    // initialize result as Identity matrix
    Matrix result(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.matrix[i][j] =
                (i == j) ? Complex(1.0f, 0.0f) : Complex(0.0f, 0.0f);
        }
    }

    Matrix base = *this;
    int exp = n;

    while (exp > 0) {
        if (exp % 2 == 1) {
            result = result * base;
        }
        exp /= 2;
        if (exp > 0) {
            base = base * base;
        }
    }

    return result;
}

/*
!================HASSAN'S PART================!
        Transpose, Inverse & Division
*/
Matrix Matrix::transpose() const {
    if (!isValid()) {
        return Matrix(-1, -1);
    }
    Matrix result(cols, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.set(j, i, get(i, j));
        }
    }
    return result;
}

Matrix Matrix::operator/(const Matrix &other) const {
    if (!(rows > 0)) {
        return Matrix(-1, -1);
    }
    if (!(isValid() && other.isValid() && (cols == other.getRows()))) {
        return Matrix(-1, -1);
    }
    Matrix dummy = other.getInverse();
    if (!dummy.isValid()) {
        return Matrix(-1, -1);
    }
    Matrix result = (*this) * dummy;
    return result;
}

Matrix Matrix::getInverse() const {
    if (!((rows > 0) && (rows == cols))) {
        return Matrix(-1, -1);
    }
    if (!isValid()) {
        return Matrix(-1, -1);
    }

    Matrix temp(rows, cols);
    Matrix identity(rows, cols);

    for (int i = 0; i < rows; i++) {
        float rowMax = 0.0f;
        for (int j = 0; j < cols; j++) {
            float m = matrix[i][j].magnitude();
            if (m < 0.0f) {
                return Matrix(-1, -1);
            }
            if (m > rowMax) {
                rowMax = m;
            }
        }
        if (rowMax == 0.0f) {
            return Matrix(-1, -1);
        }
        for (int j = 0; j < cols; j++) {
            temp.set(i, j, matrix[i][j] / rowMax);
        }
        identity.set(i, i, Complex(1.0f, 0.0f) / rowMax);
    }

    float eps = 1e-5f;

    for (int i = 0; i < rows; i++) {
        int rowNum = i;
        for (int r = i + 1; r < rows; r++) {
            if (temp.get(r, i).magnitude() > temp.get(rowNum, i).magnitude()) {
                rowNum = r;
            }
        }

        if (temp.get(rowNum, i).magnitude() < eps) {
            return Matrix(-1, -1);
        }

        if (rowNum != i) {
            for (int k = 0; k < rows; k++) {
                Complex t = temp.get(i, k);
                temp.set(i, k, temp.get(rowNum, k));
                temp.set(rowNum, k, t);

                Complex l = identity.get(i, k);
                identity.set(i, k, identity.get(rowNum, k));
                identity.set(rowNum, k, l);
            }
        }

        Complex t = temp.get(i, i);
        for (int k = 0; k < rows; k++) {
            temp.set(i, k, temp.get(i, k) / t);
            identity.set(i, k, identity.get(i, k) / t);
        }

        for (int r = 0; r < rows; r++) {
            if (r == i) {
                continue;
            }
            Complex zeroing = temp.get(r, i);
            for (int k = 0; k < rows; k++) {
                temp.set(r, k, temp.get(r, k) - zeroing * temp.get(i, k));
                identity.set(r, k,
                             identity.get(r, k) - zeroing * identity.get(i, k));
            }
        }
    }

    return identity;
}

/*
!================MOEMEN'S PART================!
    Addition, Subtraction & Determinant
*/
Matrix Matrix::operator+(const Matrix &other) const {
    // Check if both matrices are valid
    // and have the same dimensions
    if (!isValid() || !other.isValid() || rows != other.rows ||
        cols != other.cols) {

        return Matrix(-1, -1);
    }

    // Create a result matrix
    Matrix result(rows, cols);

    // Add corresponding elements
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {

            result.set(r, c, get(r, c) + other.get(r, c));
        }
    }

    return result;
}

Matrix Matrix::operator-(const Matrix &other) const {
    // Check if both matrices are valid
    // and have the same dimensions
    if (!isValid() || !other.isValid() || rows != other.rows ||
        cols != other.cols) {
        return Matrix(-1, -1);
    }

    // Create a result matrix
    Matrix result(rows, cols);

    // Subtract corresponding elements
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            result.set(r, c, get(r, c) - other.get(r, c));
        }
    }

    return result;
}

Complex Matrix::getDeterminant() const {
    if (!isValid() || rows != cols || rows <= 0) {
        return Complex();
    }

    Matrix temp = *this;

    // Scale each row to improve numerical stability.
    Complex scaleProduct(1.0f, 0.0f);

    for (int r = 0; r < rows; r++) {
        float rowMax = 0.0f;

        for (int c = 0; c < cols; c++) {
            float value = temp.get(r, c).magnitude();

            if (value < 0.0f || !isfinite(value)) {
                return Complex();
            }

            if (value > rowMax) {
                rowMax = value;
            }
        }

        if (rowMax == 0.0f) {
            return Complex(0.0f, 0.0f);
        }

        scaleProduct = scaleProduct * Complex(rowMax, 0.0f);

        for (int c = 0; c < cols; c++) {
            temp.set(r, c, temp.get(r, c) / rowMax);
        }
    }

    Complex determinant(1.0f, 0.0f);
    int sign = 1;
    const float EPSILON = 1e-7f;

    // Gaussian Elimination with Partial Pivoting.
    for (int i = 0; i < rows; i++) {

        int pivotRow = i;

        for (int r = i + 1; r < rows; r++) {
            if (temp.get(r, i).magnitude() >
                temp.get(pivotRow, i).magnitude()) {
                pivotRow = r;
            }
        }

        float pivotMagnitude = temp.get(pivotRow, i).magnitude();

        if (pivotMagnitude < 0.0f || !isfinite(pivotMagnitude)) {
            return Complex();
        }

        if (pivotMagnitude < EPSILON) {
            return Complex(0.0f, 0.0f);
        }

        // Swap rows if necessary.
        if (pivotRow != i) {
            for (int c = 0; c < cols; c++) {
                Complex value = temp.get(i, c);

                temp.set(i, c, temp.get(pivotRow, c));
                temp.set(pivotRow, c, value);
            }

            sign *= -1;
        }

        Complex pivot = temp.get(i, i);

        determinant = determinant * pivot;

        // Eliminate elements below the pivot.
        for (int r = i + 1; r < rows; r++) {

            Complex factor = temp.get(r, i) / pivot;

            for (int c = i + 1; c < cols; c++) {
                temp.set(r, c, temp.get(r, c) - factor * temp.get(i, c));
            }

            temp.set(r, i, Complex(0.0f, 0.0f));
        }
    }

    if (sign < 0) {
        determinant = Complex(-1.0f, 0.0f) * determinant;
    }

    return determinant * scaleProduct;
}
