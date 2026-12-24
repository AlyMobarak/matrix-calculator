#include "matrix.hpp"
#include <cmath>
#include <iostream>

Matrix getMatrixFromUser() {
    string in;
    getline(cin, in);
    Matrix mat(in);

    return mat;
}

using namespace std;
int main() {
    Matrix a = getMatrixFromUser();
    if (!a.isValid()) {
        cout << a.getStringRepresentation() << endl;
        return 0;
    }

    string op_line;
    getline(cin, op_line);
    if (op_line.length() != 1) {
        cout << "ERROR" << endl;
        return 0;
    }

    char op = op_line[0];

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
        string n_line;
        getline(cin, n_line);
        int n = 0;
        for (int i = n_line.length() - 1; i >= 0; i++) {
            if (n_line[i] < '0' || n_line[i] > '9') {
                cout << "ERROR" << endl; // ERROR since input is not an integer.
                return 0;
            }
            n += (n_line[i] - '0') * pow(10, i);
        }
        cout << (a ^ n).getStringRepresentation() << endl;
    } else if (op == 'T') {
        cout << a.transpose().getStringRepresentation() << endl;
    } else if (op == 'D') {
        cout << a.getDeterminant().getStringRepresentation() << endl;
    } else if (op == 'I') {
        cout << a.getInverse().getStringRepresentation() << endl;
    } else {
        cout << "ERROR" << endl;
    }
}