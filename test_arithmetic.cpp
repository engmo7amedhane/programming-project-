// Test main 2: addition and subtraction
#include "test_helpers.hpp"
int main() {
    int failures = 0;
    Matrix a = parseMatrix("[1 2;3 4]"), b = parseMatrix("[5 6;7 8]");
    expect("Addition", formatMatrix(add(a,b)), "[6 8;10 12]", failures);
    expect("Subtraction", formatMatrix(subtract(a,b)), "[-4 -4;-4 -4]", failures);
    expect("Complex addition", formatMatrix(add(parseMatrix("[1+i -i]"),
           parseMatrix("[2-3i 4i]"))), "[3-2i 3i]", failures);
    expect("Size mismatch", execute("[1 2]\n+\n[1;2]\n"), "ERROR", failures);
    return failures == 0 ? 0 : 1;
}
