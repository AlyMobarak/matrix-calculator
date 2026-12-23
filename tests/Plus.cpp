#include "matrix.hpp"
#include "complex.hpp"
#include<iostream>

Matrix Matrix::operator+(const Matrix &other) const {

    // Check if both matrices are valid
    // and have the same dimensions
    if (!isValid() || !other.isValid() ||
        rows != other.rows || cols != other.cols) {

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
