// Test main 3: multiplication, powers, identity and transpose
#include "test_helpers.hpp"
int main() {
    int failures = 0;
    Matrix a = parseMatrix("[1 2 3;4 5 6]");
    Matrix b = parseMatrix("[7 8;9 10;11 12]");
    expect("Rectangular multiplication", formatMatrix(multiply(a,b)),
           "[58 64;139 154]", failures);
    expect("Power", formatMatrix(power(parseMatrix("[1 -2.5;4 5.2]"),2)),
           "[-9 -15.5;24.8 17.04]", failures);
    expect("Complex transpose", formatMatrix(transpose(parseMatrix("[i 2-i]"))),
           "[i;2-i]", failures);
    expect("Invalid power", execute("[1 2]\n^\n2\n"), "ERROR", failures);
    return failures == 0 ? 0 : 1;
}
