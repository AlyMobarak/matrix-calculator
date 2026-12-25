#include "matrix.hpp"
#include <climits>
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

    if (!op_line.empty() && op_line.back() == '\r')
        op_line.pop_back();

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
        if (n_line.empty()) {
            cout << "ERROR" << endl;
            return 0;
        } else if (n_line.back() == '\r') {
            n_line.pop_back(); // remove extra whitespace character
        }
        int n = 0;
        for (size_t i = 0; i < n_line.length(); i++) {
            char ch = n_line[i];
            if (ch < '0' || ch > '9') {
                cout << "ERROR" << endl; // ERROR since input is not an integer.
                return 0;
            }
            int digit = ch - '0';
            if ((INT_MAX - digit) / 10 < n) {
                // integer overflow (big power entered)
                cout << "ERROR" << endl;
                return 0;
            }

            n = n * 10 + digit;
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