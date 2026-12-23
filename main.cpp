#include "matrix.hpp"
#include <iostream>
#include <limits>

Matrix getMatrixFromUser() {
    string in;
    getline(cin, in);
    Matrix mat(in);

    return mat;
}

using namespace std;
int main() {
    Matrix a = getMatrixFromUser();

    bool valid;
    do {
        valid = true;
        char op;
        if (!(cin >> op))
            break;
        cin.ignore(numeric_limits<streamsize>::max(),
                   '\n'); // Copilot: Ignore the trailing new line
        if (op == '+') {
            Matrix b = getMatrixFromUser();
            cout << (a + b).getStringRepresentation() << endl;
        } else if (op == '-') {
            Matrix b = getMatrixFromUser();
            cout << (a - b).getStringRepresentation() << endl;
        } else if (op == '*') {
            Matrix b = getMatrixFromUser();
            cout << (a * b).getStringRepresentation() << endl;
        } else if (op == '/') {
            Matrix b = getMatrixFromUser();
            cout << (a / b).getStringRepresentation() << endl;
        } else if (op == '^') {
            int n;
            cin >> n;
            cout << (a ^ n).getStringRepresentation() << endl;
        } else if (op == 'T') {
            cout << a.transpose().getStringRepresentation() << endl;
        } else if (op == 'D') {
            cout << a.getDeterminant().getStringRepresentation() << endl;
        } else if (op == 'I') {
            cout << a.getInverse().getStringRepresentation() << endl;
        } else {
            valid = false;
        }
    } while (!valid);
}