// Test main 4: determinant and inverse
#include "test_helpers.hpp"
int main() {
    int failures = 0;
    Matrix a = parseMatrix("[1 -2.5;4 5.2]");
    expect("Determinant", formatComplex(determinant(a)), "15.2", failures);
    expect("Inverse", formatMatrix(inverse(a),true),
           "[0.3421 0.1645;-0.2632 0.0658]", failures);
    expect("Row swap determinant", formatComplex(determinant(parseMatrix("[0 2;3 4]"))),
           "-6", failures);
    expect("Complex inverse", formatMatrix(inverse(parseMatrix("[1+i]")),true),
           "[0.5-0.5i]", failures);
    expect("Singular inverse", execute("[1 2;2 4]\nI\n"), "ERROR", failures);
    return failures == 0 ? 0 : 1;
}
