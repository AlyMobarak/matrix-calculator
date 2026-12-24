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
    Complex def;
    checkTest("Default Constructor", def.getStringRepresentation(), "ERROR");

    Complex negZero(-0.0f, -0.0f);
    checkTest("Negative Zero Cleanup", negZero.getStringRepresentation(), "0");       // <--- CHANGED ("0+0i" -> "0")

    checkTest("Real Only", Complex("5").getStringRepresentation(), "5");              // <--- CHANGED ("5+0i" -> "5")
    checkTest("Negative Decimal", Complex("-2.5").getStringRepresentation(), "-2.5"); // <--- CHANGED ("-2.5+0i" -> "-2.5")
    checkTest("Standalone i", Complex("i").getStringRepresentation(), "1i");          // <--- CHANGED ("0+1i" -> "1i")
    checkTest("Standalone +i", Complex("+i").getStringRepresentation(), "1i");        // <--- CHANGED ("0+1i" -> "1i")
    checkTest("Standalone -i", Complex("-i").getStringRepresentation(), "-1i");       // <--- CHANGED ("0-1i" -> "-1i")
    checkTest("Complex 3+i", Complex("3+i").getStringRepresentation(), "3+1i");
    checkTest("Complex 3-i", Complex("3-i").getStringRepresentation(), "3-1i");
    checkTest("Full Decimal Complex", Complex("-3.5+4.2i").getStringRepresentation(), "-3.5+4.2i");

    checkTest("Empty String", Complex("").getStringRepresentation(), "ERROR");
    checkTest("Letters", Complex("abc").getStringRepresentation(), "ERROR");
    checkTest("Spaces Inside", Complex("3 + 4i").getStringRepresentation(), "ERROR");
    checkTest("Double Sign", Complex("1++2i").getStringRepresentation(), "ERROR");
    checkTest("Missing i", Complex("1+2").getStringRepresentation(), "ERROR");
    checkTest("Double i", Complex("2ii").getStringRepresentation(), "ERROR");
    checkTest("Double Dot", Complex("3.5.2").getStringRepresentation(), "ERROR");
    checkTest("Dot Before i", Complex(".i").getStringRepresentation(), "ERROR");
    checkTest("Trailing Junk", Complex("3+4iabc").getStringRepresentation(), "ERROR");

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


