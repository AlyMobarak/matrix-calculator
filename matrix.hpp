// Matrix class prototype.
#include "complex.hpp"
#include <string>

using namespace std;
class Matrix {
  private:
    int rows, cols;
    float matrix[100][100];

  public:
    Matrix();
    Matrix(const string &input);
    string getStringRepresentation() const;
    bool isValid() const;

    Matrix operator+(const Matrix &other) const;
    Matrix operator-(const Matrix &other) const;
    Matrix operator*(const Matrix &other) const;
    Matrix operator*(const float &n) const;
    Matrix operator/(const Matrix &other) const;
    Matrix operator/(const float &n) const;
    Matrix operator^(const int &n) const;

    Matrix transpose() const;
    Matrix getInverse() const;
    Complex getDeterminant() const;
};