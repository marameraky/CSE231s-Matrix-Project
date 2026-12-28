// test5_row_reducer.cpp
#include <iostream>
#include <string>
#include "student5_row_reducer.h"
using namespace std;

void check(const string& name, const string& got, const string& expected) {
    cout << name << ": " << got << (got == expected ? "  PASS" : "  FAIL") << endl;
}

int main() {
    MatrixReader reader;
    RowReducer reducer;
    Matrix a, r;
    reader.parseMatrix("[1 -2.5;4 5.2]", a);
    Complex d;
    reducer.determinant(a, d);
    check("det", d.toString(), "15.2");
    return 0;
}
