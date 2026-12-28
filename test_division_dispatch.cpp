// Test main 5: division and full-program dispatch/error handling
#include "test_helpers.hpp"
int main() {
    int failures = 0;
    Matrix a = parseMatrix("[2 4;6 8]");
    Matrix b = parseMatrix("[2 0;0 4]");
    expect("Division", formatMatrix(divide(a,b),true), "[1 1;3 2]", failures);
    expect("Complex division", execute("[1+i]\n/\n[i]\n"), "[1-i]", failures);
    expect("Unknown operator", execute("[1]\nX\n"), "ERROR", failures);
    expect("Missing operand", execute("[1]\n/\n"), "ERROR", failures);
    return failures == 0 ? 0 : 1;
}
