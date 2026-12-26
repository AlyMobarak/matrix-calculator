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
    if (input.empty()) return;

    int dot_count = 0;
    int i_count = 0;
    for (int i = 0; i < input.length(); i++) {
        char c = input[i];
        bool isDigit = (c >= '0' && c <= '9');
        bool isAllowed = (c == '+' || c == '-' || c == '.' || c == 'i');

        if (!isDigit && !isAllowed) return;

        if (c == '.') {
            dot_count++;
            if (dot_count > 1) return;
        } else if (c == 'i') {
            i_count++;
            if (i_count > 1 || i != input.length() - 1) return;
        } else if ((c == '+' || c == '-') && i > 0) {
            dot_count = 0;
        }
    }

    bool hasReal = false;
    bool hasImg = false;
    int k = 0;
    int n = input.length();

    while (k < n) {
        if (hasReal && hasImg) return;
        string num = "";

        if (input[k] == '+' || input[k] == '-') {
            num += input[k];
            k++;
        }

        bool hasDigits = false;
        while (k < n && ((input[k] >= '0' && input[k] <= '9') || input[k] == '.')) {
            if (input[k] >= '0' && input[k] <= '9') hasDigits = true;
            num += input[k];
            k++;
        }

        if (k < n && input[k] == 'i') {
            if (!hasDigits && num.find('.') != string::npos) return;
            img = (num == "" || num == "+") ? 1 : (num == "-") ? -1 : stof(num);
            hasImg = true;
            k++;
        } else {
            if (!hasDigits || hasReal) return;
            real = stof(num);
            hasReal = true;
        }
    }

    mag = sqrt(pow(img, 2) + pow(real, 2));
}

string Complex::getStringRepresentation() const {
    if (mag < 0 || !isfinite(real) || !isfinite(img)) return "ERROR";


    float r = (fabs(real) < 1e-5f) ? 0.0f : real;
    float im = (fabs(img) < 1e-5f) ? 0.0f : img;

    ostringstream oss;
    if (r == 0 && im == 0) {
        oss << 0;
    } else if (im == 0) {
        oss << r;
    } else if (r == 0) {
        if (im == 1) oss << "i";
        else if (im == -1) oss << "-i";
        else oss << im << "i";
    } else {
        oss << r;
        if (im == 1) oss << "+i";
        else if (im == -1) oss << "-i";
        else if (im > 0) oss << "+" << im << "i";
        else oss << im << "i";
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
    
    double r = (double)real * other.real-(double) img * other.img ;
    double i = (double) real * other.img +(double) img * other.real;
    return Complex((float)r,(float) i);
}

Complex Complex::operator/(const Complex &other) const {
    if (other.mag <= 0 || mag < 0)
        return Complex();

    double newMag = (double)mag / other.mag;
    double r = newMag *
               ((double)rcos() * other.rcos() + (double)rsin() * other.rsin());
    double i = newMag *
               ((double)rsin() * other.rcos() - (double)rcos() * other.rsin());
    return Complex((float)r, (float)i);
}

Complex Complex::operator/(const float &n) const {
    if (n == 0 || mag < 0)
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
