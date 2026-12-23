
Complex Matrix::getDeterminant() const {

    // Check if the matrix is valid and square.
    if (!isValid() || rows != cols || rows <= 0) {
        return Complex();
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
                Complex newValue =
                    temp.get(r, c) - factor * temp.get(i, c);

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
