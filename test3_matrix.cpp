// test3_matrix.cpp
#include <iostream>
#include <string>
#include "student3_matrix.h"
using namespace std;

void check(const string& name, const string& got, const string& expected) {
    cout << name << ": " << got << (got == expected ? "  PASS" : "  FAIL") << endl;
}

int main() {
    MatrixReader reader;
    Matrix m;
    check("valid", reader.parseMatrix("[1 -2.5;4 5.2]", m) ? m.toString() : "ERROR", "[1 -2.5;4 5.2]");
    check("columns", reader.parseMatrix("[1 2 3;4 5]", m) ? "OK" : "ERROR", "ERROR");
    return 0;
}
