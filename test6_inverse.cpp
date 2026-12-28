// test6_inverse.cpp
#include <iostream>
#include <string>
#include "student6_inverse.h"
using namespace std;

void check(const string& name, const string& got, const string& expected) {
    cout << name << ": " << got << (got == expected ? "  PASS" : "  FAIL") << endl;
}

int main() {
    MatrixReader reader;
    InverseSolver solver;
    Matrix a, r;
    reader.parseMatrix("[1 -2.5;4 5.2]", a);
    solver.inverseMatrix(a, r);
    check("inverse", r.toString(), "[0.3421 0.1645;-0.2632 0.0658]");
    solver.divideMatrices(a, a, r);
    check("divide", r.toString(), "[1 0;0 1]");
    return 0;
}
