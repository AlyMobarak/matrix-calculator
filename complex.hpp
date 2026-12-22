// Complex class prototype.
#pragma once
#include <string>

class Complex {
private:
    float real;
    float img;
    float mag;

    float rcos() const;
    float rsin() const;

public:
    Complex();
    Complex(const float &r, const float &i);
    Complex(const std::string &input);

    std::string getStringRepresentation();
    std::string getStringRepresentation() const;

    Complex operator+(const Complex &other) const;
    Complex operator-(const Complex &other) const;
    Complex operator*(const Complex &other) const;
    Complex operator/(const Complex &other) const;
    Complex operator/(const float &n) const;

    Complex conjugate() const;
    float magnitude() const;

    float getReal() const;
    float getImg() const;
};
