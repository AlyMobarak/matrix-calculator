#include "../complex.hpp"
#include <iostream>
#include <string>
using namespace std;

void checkTest(string testName, string actual, string expected) {
    if (actual == expected) {
        cout << "[PASS] " << testName << " -> " << actual << endl;
    } else {
        cout << "[FAIL] " << testName << " -> Got: " << actual << " | Expected: " << expected << endl;
    }
}

int main() {
    // 1. Default constructor & zero cleanup
    Complex def;
    checkTest("Default Constructor", def.getStringRepresentation(), "ERROR");

    Complex negZero(-0.0f, -0.0f);
    checkTest("Negative Zero Cleanup", negZero.getStringRepresentation(), "0");

    Complex tinyNoise(1e-7f, -1e-7f);
    checkTest("Tiny Float Noise Cleanup", tinyNoise.getStringRepresentation(), "0");

    // 2. Valid string parsing & unit imaginary formatting
    checkTest("Real Only", Complex("5").getStringRepresentation(), "5");
    checkTest("Negative Decimal", Complex("-2.5").getStringRepresentation(), "-2.5");
    checkTest("Standalone i", Complex("i").getStringRepresentation(), "i");
    checkTest("Standalone +i", Complex("+i").getStringRepresentation(), "i");
    checkTest("Standalone -i", Complex("-i").getStringRepresentation(), "-i");
    checkTest("Complex 3+i", Complex("3+i").getStringRepresentation(), "3+i");
    checkTest("Complex 3-i", Complex("3-i").getStringRepresentation(), "3-i");
    checkTest("Complex 3+1i", Complex("3+1i").getStringRepresentation(), "3+i");
    checkTest("Full Decimal Complex", Complex("-3.5+4.2i").getStringRepresentation(), "-3.5+4.2i");

    // 3. Invalid string inputs (must return ERROR)
    checkTest("Empty String", Complex("").getStringRepresentation(), "ERROR");
    checkTest("Lowercase Letters", Complex("abc").getStringRepresentation(), "ERROR");
    checkTest("Uppercase Letters", Complex("ABC").getStringRepresentation(), "ERROR");
    checkTest("Spaces Inside", Complex("3 + 4i").getStringRepresentation(), "ERROR");
    checkTest("Double Sign", Complex("1++2i").getStringRepresentation(), "ERROR");
    checkTest("Missing i", Complex("1+2").getStringRepresentation(), "ERROR");
    checkTest("Double i", Complex("2ii").getStringRepresentation(), "ERROR");
    checkTest("Digits After i", Complex("2i3").getStringRepresentation(), "ERROR");
    checkTest("Double Dot", Complex("3.5.2").getStringRepresentation(), "ERROR");
    checkTest("Dot Before i", Complex(".i").getStringRepresentation(), "ERROR");
    checkTest("Trailing Junk", Complex("3+4iabc").getStringRepresentation(), "ERROR");

    // 4. Arithmetic & division by zero
    Complex a(3, 4);
    Complex b(1, -2);
    Complex zero(0, 0);

    checkTest("Addition", (a + b).getStringRepresentation(), "4+2i");
    checkTest("Subtraction", (a - b).getStringRepresentation(), "2+6i");
    checkTest("Conjugate", a.conjugate().getStringRepresentation(), "3-4i");
    checkTest("Scalar Division", (a / 2).getStringRepresentation(), "1.5+2i");
    checkTest("Complex Division by Zero", (a / zero).getStringRepresentation(), "ERROR");
    checkTest("Scalar Division by Zero", (a / 0).getStringRepresentation(), "ERROR");

    return 0;
}
