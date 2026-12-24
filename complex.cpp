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
    real = 0;
    img = 0;
    mag = -1;
    if (input.empty())
        return;

    bool hasReal = false;
    bool hasImg = false;
    int k = 0;
    int n = input.length();

    while (k < n) {
        if (hasReal && hasImg)
            return;

        string num = "";

        if (input[k] == '+' || input[k] == '-') {
            num += input[k];
            k++;
        }

        int dots = 0;
        bool hasDigits = false;
        while (k < n &&
               ((input[k] >= 48 && input[k] <= 57) || input[k] == 46)) {
            if (input[k] == 46) {
                dots++;
                if (dots > 1)
                    return;
            } else {
                hasDigits = true;
            }
            num += input[k];
            k++;
        }

        if (k < n && input[k] == 105) {
            if (hasImg)
                return;
            if (!hasDigits && dots > 0)
                return;
            img = (num == "" || num == "+") ? 1 : (num == "-") ? -1 : stof(num);
            hasImg = true;
            k++;
        } else {
            if (!hasDigits || hasReal)
                return;
            real = stof(num);
            hasReal = true;
        }
    }

    mag = sqrt(pow(img, 2) + pow(real, 2));
}

string Complex::getStringRepresentation() const {
    if (mag < 0 || !isfinite(real) || !isfinite(img))
        return "ERROR";

    float r = (fabs(real) < 1e-5f) ? 0.0f : real;
    float im = (fabs(img) < 1e-5f) ? 0.0f : img;

    ostringstream oss;
    if (r == 0 && im == 0) {
        oss << 0;
    } else if (im == 0) {
        oss << r;
    } else if (r == 0) {
        if (fabs(im) == 1)
            oss << (im > 0 ? "i" : "-i");
        else
            oss << im << "i";
    } else if (fabs(im) == 1) {
        if (im > 0)
            oss << r << "+i";
        else
            oss << r << "-i";
    } else if (im > 0) {
        oss << r << "+" << im << "i";
    } else {
        oss << r << im << "i";
    }
    return oss.str();
}


Complex Complex::operator+(const Complex &other) const {
    if (other.mag < 0 || mag < 0)
        return Complex();
    return Complex(real + other.real, img + other.img);
}

Complex Complex::operator-(const Complex &other) const {
    if (other.mag < 0 || mag < 0)
        return Complex();
    return Complex(real - other.real, img - other.img);
}

Complex Complex::operator*(const Complex &other) const {
    if (other.mag < 0 || mag < 0)
        return Complex();

    float newMag = mag * other.mag;
    float r = newMag * (rcos() * other.rcos() - rsin() * other.rsin());
    float i = newMag * (rsin() * other.rcos() + rcos() * other.rsin());
    return Complex(r, i);
}

Complex Complex::operator/(const Complex &other) const {
    if (other.mag < 0 || mag < 0)
        return Complex();

    double newMag = (double)mag / other.mag;
    double r = newMag *
               ((double)rcos() * other.rcos() + (double)rsin() * other.rsin());
    double i = newMag *
               ((double)rsin() * other.rcos() - (double)rcos() * other.rsin());
    return Complex((float)r, (float)i);
}

Complex Complex::operator/(const float &n) const {
    if (mag < 0)
        return Complex();

    double a = (double)real / n;
    double b = (double)img / n;

    return Complex((float)a, (float)b);
}

Complex Complex::conjugate() const {
    if (mag < 0)
        return Complex();
    return Complex(real, -1 * img);
}

float Complex::magnitude() const { return mag; }

float Complex::getReal() const { return real; }

float Complex::getImg() const { return img; }
