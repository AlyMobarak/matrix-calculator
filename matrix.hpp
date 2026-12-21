// Matrix class prototype.
// NOTE: IF "ERROR" SHOULD BE PRINTED, RETURN A MATRIX WITH ROWS = -1 AND COLS =
// -1
#pragma once
#include "complex.hpp"
#include <string>

using namespace std;
class Matrix {
  private:
    int rows, cols;
    Complex matrix[100][100];

  public:
    Matrix();
    Matrix(int r, int c);
    Matrix(const string &input);
    string getStringRepresentation() const;
    bool isValid() const;

    Matrix operator+(const Matrix &other) const;
    Matrix operator-(const Matrix &other) const;
    Matrix operator*(const Matrix &other) const;
    Matrix operator/(const Matrix &other) const;
    Matrix operator^(const int &n) const;

    Matrix transpose() const;
    Matrix getInverse() const;
    Complex getDeterminant() const;

    int getRows() const;
    int getCols() const;
    Complex get(int i, int j) const;
    void set(int i, int j, const Complex &element);
};