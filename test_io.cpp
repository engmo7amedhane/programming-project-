// Test main 1: storage, parser and output formatting
#include "test_helpers.hpp"
int main() {
    int failures = 0;
    Matrix a = parseMatrix("[1 -2.5;4 5.2]");
    expect("Real matrix format", formatMatrix(a), "[1 -2.5;4 5.2]", failures);
    expect("Complex syntax", formatMatrix(parseMatrix("[i -i;1+2i 3-4i]")),
           "[i -i;1+2i 3-4i]", failures);
    expect("Exponent parsing", to_string(parsePower("12")), "12", failures);
    expect("Inconsistent row", execute("[1 2;3]\nT\n"), "ERROR", failures);
    return failures == 0 ? 0 : 1;
}
