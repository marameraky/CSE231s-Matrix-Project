// test4_arithmetic.cpp
#include <iostream>
#include <string>
#include "student4_arithmetic.h"
using namespace std;

void check(const string& name, const string& got, const string& expected) {
    cout << name << ": " << got << (got == expected ? "  PASS" : "  FAIL") << endl;
}

int main() {
    MatrixReader reader;
    MatrixArithmetic math;
    Matrix a, r;
    reader.parseMatrix("[1 -2.5;4 5.2]", a);
    math.addMatrices(a, a, r);
    check("add", r.toString(), "[2 -5;8 10.4]");
    math.subtractMatrices(a, a, r);
    check("sub", r.toString(), "[0 0;0 0]");
    check("T", math.transposeMatrix(a).toString(), "[1 4;-2.5 5.2]");
    math.multiplyMatrices(a, a, r);
    check("multiply", r.toString(), "[-9 -15.5;24.8 17.04]");
    math.powerMatrix(a, 2, r);
    check("power", r.toString(), "[-9 -15.5;24.8 17.04]");
    return 0;
}
