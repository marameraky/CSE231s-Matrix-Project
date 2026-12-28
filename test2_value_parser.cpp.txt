// test2_value_parser.cpp
#include <iostream>
#include <string>
#include "student2_value_parser.h"
using namespace std;

void check(const string& name, const string& got, const string& expected) {
    cout << name << ": " << got << (got == expected ? "  PASS" : "  FAIL") << endl;
}

int main() {
    Complex z;
    int p;
    ValueParser parser;
    check("complex", parser.parseComplex("2-3i", z) ? z.toString() : "ERROR", "2-3i");
    check("letters", parser.parseComplex("a", z) ? "OK" : "ERROR", "ERROR");
    check("power 2.5", parser.parsePower("2.5", p) ? "OK" : "ERROR", "ERROR");
    return 0;
}
