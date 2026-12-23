#include "complex.hpp"
#include <cmath>
#include <sstream>
using namespace std;

float Complex::rcos() const { return (mag == 0) ? 0 : real / mag; }

float Complex::rsin() const { return (mag == 0) ? 0 : img / mag; }

Complex::Complex() {
    real = 0;
    img = 0;
    mag = -1;
}

Complex::Complex(const float &r, const float &i) {
    real = r;
    img = i;
    mag = sqrt(pow(img, 2) + pow(real, 2));
}

Complex::Complex(const string &input) {
    string str = input;
    real = 0;
    img = 0;
    size_t iPos = str.find('i');
    if (iPos == string::npos) {
        real = stof(str);
    } else {
        str.erase(iPos, 1);
        size_t opPos = str.find_first_of("+-", 1);

        if (opPos == string::npos) {
            img = (str == "" || str == "+") ? 1 : (str == "-") ? -1 : stof(str);
        } else {
            real = stof(str.substr(0, opPos));
            string im = str.substr(opPos);
            img = (im == "+") ? 1 : (im == "-") ? -1 : stof(im);
        }
    }
    mag = sqrt(pow(img, 2) + pow(real, 2));
}

string Complex::getStringRepresentation() const {
    if (mag < 0)
        return "ERROR";
    ostringstream oss;
    oss << real;
    if (img >= 0) {
        oss << "+" << img << "i";
    } else {
        oss << img << "i";
    }
    return oss.str();
}

string Complex::getStringRepresentation() {
    return static_cast<const Complex *>(this)->getStringRepresentation();
}

Complex Complex::operator+(const Complex &other) const {
    return Complex(real + other.real, img + other.img);
}

Complex Complex::operator-(const Complex &other) const {
    return Complex(real - other.real, img - other.img);
}

Complex Complex::operator*(const Complex &other) const {
    float newMag = mag * other.mag;
    float r = newMag * (rcos() * other.rcos() - rsin() * other.rsin());
    float i = newMag * (rsin() * other.rcos() + rcos() * other.rsin());
    return Complex(r, i);
}

Complex Complex::operator/(const Complex &other) const {
    float newMag = mag / other.mag;
    float r = newMag * (rcos() * other.rcos() + rsin() * other.rsin());
    float i = newMag * (rsin() * other.rcos() - rcos() * other.rsin());
    return Complex(r, i);
}

Complex Complex::operator/(const float &n) const {
    return Complex(real / n, img / n);
}

Complex Complex::conjugate() const { return Complex(real, -1 * img); }

float Complex::magnitude() const { return mag; }

float Complex::getReal() const { return real; }

float Complex::getImg() const { return img; }
