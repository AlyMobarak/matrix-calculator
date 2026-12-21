// This is where we define the functions for the Matrix class.
#include "matrix.hpp"
#include "complex.hpp"
#include <iostream>

bool validateComplex(const string &input) { return true; }

Matrix::Matrix() {
    rows = -1;
    cols = -1;
}

Matrix::Matrix(int r, int c) {
    rows = r;
    cols = c;
}

Matrix::Matrix(const string &input) {
    rows = -1;
    cols = -1;
    int i = 0;

    if (input[i] != '[')
        return;
    i++;

    int col = 0, row = 0;
    string curr = "";
    while (input[i] != ']') {
        cout << i;
        cout << " Reading: " << input[i] << endl;
        if (input[i] == ' ') {
            if (!validateComplex(curr))
                return;
            matrix[row][col] = Complex(curr);
            col++;
            curr = "";
            i++;
            continue;
        }

        if (input[i] == ';') {
            if (col + 1 != cols && cols != -1)
                return;
            else {
                if (!validateComplex(curr))
                    return;
                matrix[row][col] = Complex(curr);
                cols = col + 1;
                col = 0;
                row++;
                curr = "";
                i++;
                continue;
            }
        }

        curr += input[i];
        i++;
    }

    if (!validateComplex(curr))
        return;
    matrix[row][col] = Complex(curr);
    rows = row + 1;
}

string Matrix::getStringRepresentation() const {
    cout << rows << cols << endl;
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

bool Matrix::isValid() const { return cols >= 0 && rows >= 0; }
int Matrix::getRows() const { return rows; }
int Matrix::getCols() const { return cols; }
Complex Matrix::get(int i, int j) const { return matrix[i][j]; }
void Matrix::set(int i, int j, const Complex &element) {
    matrix[i][j] = element;
}