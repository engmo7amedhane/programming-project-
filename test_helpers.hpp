#pragma once
#define MATRIX_NO_MAIN
#include "../main.cpp"

inline void expect(const string& label, const string& actual,
                   const string& expected, int& failures) {
    bool passed = actual == expected;
    cout << label << "\n  Expected: " << expected
         << "\n  Actual:   " << actual
         << "\n  " << (passed ? "PASS" : "FAIL") << "\n";
    if (!passed) ++failures;
}

inline string execute(const string& text) {
    istringstream input(text);
    ostringstream output;
    run(input, output);
    return trim(output.str());
}
