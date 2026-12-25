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
// -------------------------------------------------------------------
// 1) Transpose: flips rows into columns -> returns a new (cols x rows) matrix.
//    const at the end guarantees the original matrix is read-only.
// -------------------------------------------------------------------
Matrix Matrix::transpose() const {
    if (!isValid()) {
        return Matrix(-1,
                      -1); // Invalid matrix -> return ERROR sentinel (-1, -1)
    }
    Matrix result(cols, rows); // Swapped dimensions: old cols become new rows
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.set(j, i, get(i, j)); // Element (i, j) moves to (j, i)
        }
    }
    return result;
}

// -------------------------------------------------------------------
// 2) Division: A / B = A * B^-1  (reuses getInverse() and operator*).
//    Note: A (*this) does NOT need to be square; only B (other) must be square
//    and invertible, and A's cols must equal B's rows.
// -------------------------------------------------------------------
Matrix Matrix::operator/(const Matrix &other) const {
    if (!(rows > 0)) {
        return Matrix(-1, -1); // Empty/invalid left matrix -> ERROR
    }
    if (!(isValid() && other.isValid() && (cols == other.getRows()))) {
        return Matrix(
            -1, -1); // Either matrix invalid or dimensions cannot multiply
    }
    // Compute B^-1 once and store it in dummy so we don't compute it twice.
    // If B is non-square or singular (det == 0), getInverse() returns
    // Matrix(-1, -1).
    Matrix dummy = other.getInverse();
    if (!dummy.isValid()) {
        return Matrix(-1,
                      -1); // B has no inverse -> division impossible -> ERROR
    }
    // (*this) is the left matrix A; multiply A by B^-1 using teammate's
    // operator*.
    Matrix result = (*this) * dummy;
    return result;
}

// -------------------------------------------------------------------
// 3) Inverse: Gauss-Jordan Elimination O(n^3) with Row Scaling & Partial
// Pivoting.
//    Goal: apply the same row operations to [temp | identity] until temp
//    becomes I; then identity has transformed into A^-1.
// -------------------------------------------------------------------
Matrix Matrix::getInverse() const {
    // Only valid, non-empty square matrices (rows == cols > 0) can have an
    // inverse.
    if (!((rows > 0) && (rows == cols))) {
        return Matrix(-1, -1);
    }
    if (!isValid()) {
        return Matrix(-1, -1);
    }

    // temp holds a modifiable copy of the original matrix (matrix is const
    // here). identity starts as the scaled identity matrix and becomes A^-1 at
    // the end.
    Matrix temp(rows, cols);
    Matrix identity(rows, cols);

    // STEP 0 — Row Scaling (Equilibration):
    // Divide each row by its own largest element magnitude (rowMax) so every
    // row starts with max magnitude = 1. Why: prevents false ERROR on matrices
    // with huge & tiny rows together (e.g. [10000 0;0 0.01]) or tiny valid
    // matrices (e.g. [0.0000005 0;0 0.0000005]).
    for (int i = 0; i < rows; i++) {
        float rowMax = 0.0f; // Largest magnitude found in row i so far
        for (int j = 0; j < cols; j++) {
            float m = matrix[i][j].magnitude(); // Current cell's magnitude
            if (m < 0.0f) {
                return Matrix(
                    -1, -1); // mag == -1 means invalid Complex element -> ERROR
            }
            if (m > rowMax) {
                rowMax = m;
            }
        }
        // If an entire row is zero, the matrix is singular -> no inverse
        // exists.
        if (rowMax == 0.0f) {
            return Matrix(-1, -1);
        }
        // Copy row i into temp and scale it by float rowMax (uses Complex /
        // float).
        for (int j = 0; j < cols; j++) {
            temp.set(i, j, matrix[i][j] / rowMax);
        }
        // Apply the exact same division to row i of identity (only diagonal (i,
        // i) is 1).
        identity.set(i, i, Complex(1.0f, 0.0f) / rowMax);
    }

    // Zero tolerance (epsilon): since every row is scaled to ~1, any pivot
    // smaller than 1e-5 is treated as float rounding leftover (effectively
    // zero).
    float eps = 1e-5f;

    // Main Gauss-Jordan loop: fix one column i at a time (make diagonal = 1,
    // rest = 0).
    for (int i = 0; i < rows; i++) {
        // STEP 1 — Partial Pivoting:
        // Search from row i down to the last row to find the row with the
        // largest magnitude in column i. Why: avoids dividing by 0 or tiny
        // numbers, keeping float rounding errors tiny (prevents bugs like [3
        // 7;27 63] giving a huge fake inverse).
        int rowNum = i;
        for (int r = i + 1; r < rows; r++) {
            if (temp.get(r, i).magnitude() > temp.get(rowNum, i).magnitude()) {
                rowNum = r;
            }
        }

        // If even the largest candidate in column i is < eps, the whole lower
        // column is effectively zero -> matrix is singular (det == 0) -> return
        // ERROR.
        if (temp.get(rowNum, i).magnitude() < eps) {
            return Matrix(-1, -1);
        }

        // Swap row i with rowNum (only if a larger row was found below row i).
        // Must swap in BOTH temp and identity so the two matrices stay
        // equivalent.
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

        // STEP 2 — Normalize row i:
        // Save the diagonal element t FIRST (before dividing overwrites temp(i,
        // i) with 1), then divide every column k in row i of BOTH temp and
        // identity by t.
        Complex t = temp.get(i, i);
        for (int k = 0; k < rows; k++) {
            temp.set(i, k, (temp.get(i, k) / t));
            identity.set(i, k, (identity.get(i, k) / t));
        }

        // STEP 3 — Eliminate column i (above AND below row i):
        // For every other row r != i, save zeroing = temp(r, i) FIRST, then do:
        //   row[r] = row[r] - zeroing * row[i]
        // across all columns k in BOTH temp and identity.
        for (int r = 0; r < rows; r++) {
            if (r == i) {
                continue; // Never subtract the normalized pivot row from itself
            }
            Complex zeroing = temp.get(r, i);
            for (int k = 0; k < rows; k++) {
                temp.set(r, k, temp.get(r, k) - zeroing * temp.get(i, k));
                identity.set(r, k,
                             identity.get(r, k) - zeroing * identity.get(i, k));
            }
        }
    }

    // temp is now the identity matrix I, so identity has become A^-1.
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
