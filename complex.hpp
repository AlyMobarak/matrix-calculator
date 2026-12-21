// Complex class prototype.
#pragma once
#include <string>

using namespace std;
class Complex {
  private:
    float real, img;

  public:
    Complex();
    Complex(const float &r, const float &i);
    Complex(const string &input);
    string getStringRepresentation() const;

    Complex operator+(const Complex &other) const;
    Complex operator-(const Complex &other) const;
    Complex operator*(const Complex &other) const;
    Complex operator*(const float &n) const;
    Complex operator/(const Complex &other) const;
    Complex operator/(const float &n) const;
    Complex conjugate() const;
    float magnitude() const;

    float getReal() const;
    float getImg() const;
};