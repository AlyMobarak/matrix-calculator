// Complex class prototype.
#include <string>

using namespace std;
class Complex {
  private:
    float real, img;

  public:
    Complex();
    Complex(const float &r, const float &i);
    Complex(const string &input);
    string getStringRepresentation();

    Complex operator+(const Complex &other) const;
    Complex operator-(const Complex &other) const;
    Complex operator*(const Complex &other) const;
    Complex operator*(const float &n) const;
    Complex operator/(const Complex &other) const;
    Complex operator/(const float &n) const;
    Complex conjugate() const;
};