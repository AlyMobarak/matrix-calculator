
#include "matrix.hpp"
#include "complex.hpp"

// Calculate determinant using Gauss-Jordan Elimination
bool Matrix::getDeterminant(Complex &det) const {

    // Step 1: Check if the matrix is valid and square
    if (!isValid() || rows <= 0 || rows != cols) {
        return false;
    }

    // Step 2: Create a copy to preserve the original matrix
    Matrix temp = *this;

    // Step 3: Initialize determinant and row swap sign
    det = Complex(1, 0);
    int sign = 1;

    // Step 4: Process each pivot column
    for (int i = 0; i < rows; i++) {

        // Find the row with the largest pivot magnitude
        int pivotRow = i;

        for (int r = i + 1; r < rows; r++) {
            if (temp.get(r, i).magnitude() >
                temp.get(pivotRow, i).magnitude()) {
                pivotRow = r;
            }
        }

        // If the pivot is approximately zero,
        // the determinant is zero
        if (temp.get(pivotRow, i).magnitude() < 1e-6) {
            det = Complex(0, 0);
            return true;
        }

        // Swap rows when necessary
        if (pivotRow != i) {
            for (int c = 0; c < cols; c++) {
                Complex t = temp.get(i, c);
                temp.set(i, c, temp.get(pivotRow, c));
                temp.set(pivotRow, c, t);
            }

            // Every row swap reverses the determinant sign
            sign *= -1;
        }

        // Store the pivot before normalizing the row
        Complex pivot = temp.get(i, i);

        // Multiply determinant by the original pivot value
        det = det * pivot;

        // Normalize the pivot row to make the pivot equal to 1
        for (int c = 0; c < cols; c++) {
            temp.set(i, c, temp.get(i, c) / pivot);
        }

        // Eliminate all other elements in the pivot column
        // This includes elements above and below the pivot
        for (int r = 0; r < rows; r++) {

            // Do not modify the pivot row
            if (r == i) {
                continue;
            }

            // Store the element that must become zero
            Complex factor = temp.get(r, i);

            // Subtract the appropriate multiple of the pivot row
            for (int c = 0; c < cols; c++) {
                temp.set(r, c,
                    temp.get(r, c) -
                    factor * temp.get(i, c));
            }
        }
    }

    // Apply the sign change caused by row swaps
    if (sign == -1) {
        det = Complex(-1, 0) * det;
    }

    // Calculation completed successfully
    return true;
}
