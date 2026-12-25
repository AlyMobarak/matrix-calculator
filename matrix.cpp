// This is where we define the functions for the Matrix class.
#include "matrix.hpp"
#include "complex.hpp"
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
            result += matrix[r][c].getStringRepresentation();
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
    if (i < 0 || i >= rows || j < 0 || j >= cols)
        return Complex();
    return matrix[i][j];
}
void Matrix::set(int i, int j, const Complex &element) {
    if (i < 0 || i >= rows || j < 0 || j >= cols)
        return;
    matrix[i][j] = element;
}

/*
!================ABDALLAH'S PART================!
            Multiplication & Power
*/
Matrix Matrix::operator*(const Matrix &other) const {
    // check that both matrix are valid and columns of first equal rows of second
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

Matrix Matrix::operator^(const int &n) const
{
    // check matrix is valid, square, and power is positive
    if (!isValid() || rows != cols || n <= 0)
    {
        return Matrix(); // prints "ERROR"
    }

    // initialize result as Identity matrix
    Matrix result(rows, cols);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result.matrix[i][j] = (i == j) ? Complex(1.0f, 0.0f) : Complex(0.0f, 0.0f);
        }
    }

    Matrix base = *this;
    int exp = n;

    while (exp > 0)
    {
        if (exp % 2 == 1)
        {
            result = result * base;
        }
        exp /= 2;
        if (exp > 0)
        {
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
    } // check if the matrix is valid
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
        identity.set(i, i, Complex(1, 0));
    }
    // Find the largest element magnitude in the whole matrix so our zero
    // tolerance scales with the matrix's values (float has ~7 digits of precision).
    float maxVal = 0.0f;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j].magnitude() > maxVal) {
                maxVal = matrix[i][j].magnitude();
            }
            temp.set(i, j, matrix[i][j]); // Copy original matrix into temp because getInverse() is const
        }
    }

    // Scale-aware tolerance: catches tiny float rounding leftovers (e.g. [3 7;27 63]
    // or [300000 700000;2700000 6300000]) as zero instead of dividing by them.
    float eps = 1e-5f * maxVal;
    // Keep a minimum floor of 1e-6 so all-zero matrices (maxVal == 0) still trigger ERROR.
    if (eps < 1e-6f) {
        eps = 1e-6f;
    }

    for (int i = 0; i < rows; i++) {
        // Partial Pivoting: start assuming row i has the largest value in column i,
        // then check all rows below it to bring the largest magnitude to the diagonal.
        //to avoids dividing by small numbers, which keeps float rounding errors tiny.
        int rowNum = i;
        for (int r = i + 1; r < rows; r++) {
            if (temp.get(r, i).magnitude() > temp.get(rowNum, i).magnitude()) {
                rowNum = r;
            }
        }

        // If even the largest candidate in column i is smaller than eps, the column
        // is effectively zero -> matrix is singular (no inverse exists) -> return ERROR.
        if (temp.get(rowNum, i).magnitude() < eps) {
            return Matrix(-1, -1);
        }

        // Only swap if a better (larger) row was found below row i; apply the exact
        // same swap to both temp and identity to keep [temp | identity] equivalent.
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
        Complex t = temp.get(i, i); // used for storing the value that we will divide by
        for (int k = 0; k < rows; k++) {
            temp.set(i, k, (temp.get(i, k) / t));
            identity.set(i, k, (identity.get(i, k) / t));
        }
        for (int r = 0; r < rows; r++) {                                          // making the other rows zero in the current column
            if (r == i) {
                continue;
            }
            Complex zeroing = temp.get(r, i);
            for (int k = 0; k < rows; k++) {
                temp.set(r, k,
                         (Complex(-1, 0) * zeroing * temp.get(i, k) +
                          temp.get(r, k)));
                identity.set(r, k,
                             Complex(-1, 0) * zeroing * identity.get(i, k) +
                                 identity.get(r, k));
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
    // Check if the matrix is valid and square.
    if (!isValid() || rows != cols || rows <= 0) {
        return Complex(); // return an invalid complex number that prints ERROR
    }

    // Create a copy to preserve the original matrix.
    Matrix temp = *this;

    // Initialize determinant and row-swap sign.
    Complex determinant(1.0f, 0.0f);
    int sign = 1;

    // Gaussian Elimination with Partial Pivoting.
    for (int i = 0; i < rows; i++) {

        // Find the row with the largest pivot magnitude.
        int pivotRow = i;

        for (int r = i + 1; r < rows; r++) {
            if (temp.get(r, i).magnitude() >
                temp.get(pivotRow, i).magnitude()) {
                pivotRow = r;
            }
        }

        // If the pivot is approximately zero, determinant is zero.
        if (temp.get(pivotRow, i).magnitude() < 1e-6) {
            return Complex(0.0f, 0.0f);
        }

        // Swap rows when necessary.
        if (pivotRow != i) {
            for (int c = 0; c < cols; c++) {
                Complex swapTemp = temp.get(i, c);
                temp.set(i, c, temp.get(pivotRow, c));
                temp.set(pivotRow, c, swapTemp);
            }

            sign *= -1;
        }

        // Get the pivot and multiply it into the determinant.
        Complex pivot = temp.get(i, i);
        determinant = determinant * pivot;

        // Eliminate elements below the pivot.
        for (int r = i + 1; r < rows; r++) {

            Complex factor = temp.get(r, i) / pivot;

            for (int c = i; c < cols; c++) {
                Complex newValue = temp.get(r, c) - factor * temp.get(i, c);

                temp.set(r, c, newValue);
            }
        }
    }

    // Correct the determinant sign after row swaps.
    if (sign == -1) {
        determinant = Complex(-1.0f, 0.0f) * determinant;
    }

    return determinant;
}
