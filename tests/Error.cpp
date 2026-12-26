
/*
!================MOEMEN'S PART================!
    Addition, Subtraction & Determinant
*/

Matrix Matrix::operator+(const Matrix &other) const {
    if (!isValid() || !other.isValid() ||
        rows != other.rows || cols != other.cols) {
        return Matrix(-1, -1);
    }

    Matrix result(rows, cols);

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            result.set(r, c, get(r, c) + other.get(r, c));
        }
    }

    return result;
}

Matrix Matrix::operator-(const Matrix &other) const {
    if (!isValid() || !other.isValid() ||
        rows != other.rows || cols != other.cols) {
        return Matrix(-1, -1);
    }

    Matrix result(rows, cols);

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

        float pivotMagnitude =
            temp.get(pivotRow, i).magnitude();

        if (pivotMagnitude < 0.0f ||
            !isfinite(pivotMagnitude)) {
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
                temp.set(r, c,
                    temp.get(r, c) -
                    factor * temp.get(i, c));
            }

            temp.set(r, i, Complex(0.0f, 0.0f));
        }
    }

    if (sign < 0) {
        determinant =
            Complex(-1.0f, 0.0f) * determinant;
    }

    return determinant * scaleProduct;
}
