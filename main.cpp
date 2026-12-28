
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <complex>
#include <cmath>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <stdexcept>
#include <regex>
#include <cstdlib>
#include <cstdint>
#include <cctype>
#include <memory>
#include <locale>

using namespace std;
using Complex = complex<double>;

const int MAX_SIZE = 100;
const double PIVOT_TOLERANCE = 10 * numeric_limits<double>::epsilon();


const bool MENU_MODE = false;

// ---------- Matrix storage ----------
class Matrix {
private:
    int rowCount, columnCount;
    vector<vector<Complex>> values;

public:
    Matrix(int r, int c) : rowCount(r), columnCount(c) {
        if (r < 1 || r > MAX_SIZE || c < 1 || c > MAX_SIZE)
            throw runtime_error("Invalid matrix dimensions");
        values.resize(r, vector<Complex>(c, Complex(0, 0)));
    }

    int rows() const { return rowCount; }
    int cols() const { return columnCount; }
    bool isSquare() const { return rowCount == columnCount; }
    bool sameSize(const Matrix& other) const {
        return rows() == other.rows() && cols() == other.cols();
    }

    Complex& at(int r, int c) { return values[r][c]; }
    const Complex& at(int r, int c) const { return values[r][c]; }

    void swapRows(int a, int b) { swap(values[a], values[b]); }
};

// ---------- Input and output ----------
void checkFinite(Complex value) {
    if (!isfinite(value.real()) || !isfinite(value.imag()))
        throw runtime_error("Non-finite numeric result");
}

string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n\f\v");
    if (first == string::npos) return "";
    size_t last = text.find_last_not_of(" \t\r\n\f\v");
    return text.substr(first, last - first + 1);
}

bool isReal(const string& token) {
    static const regex number(
        R"([+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?)");
    return regex_match(token, number);
}

double parseReal(const string& token) {
    if (!isReal(token)) {
        string message = "\"" + token + "\" is not a number";
        size_t sign = token.find_first_of("+-", 1);
        if (sign != string::npos && isReal(token.substr(0, sign)) &&
            isReal(token.substr(sign)))
            message += ", a space is missing: " + token.substr(0, sign) +
                       " " + token.substr(sign);
        throw runtime_error(message);
    }
    double value = strtod(token.c_str(), nullptr);
    if (!isfinite(value)) throw runtime_error("\"" + token + "\" is too large");
    return value;
}

Complex parseComplex(const string& token) {
    if (token.empty()) throw runtime_error("Missing value");

    if (token.back() != 'i') return Complex(parseReal(token), 0);

    
    string body = token.substr(0, token.size() - 1);
    size_t separator = string::npos;
    for (size_t k = 1; k < body.size(); ++k) {
        if ((body[k] == '+' || body[k] == '-') &&
            body[k - 1] != 'e' && body[k - 1] != 'E') {
            separator = k;
            break;
        }
    }
    double real = 0;
    string imaginary = body;
    if (separator != string::npos) {
        real = parseReal(body.substr(0, separator));
        imaginary = body.substr(separator);
    }

    double imag = 0;
    if (imaginary.empty() || imaginary == "+") imag = 1;
    else if (imaginary == "-") imag = -1;
    else imag = parseReal(imaginary);
    return Complex(real, imag);
}

Matrix parseMatrix(const string& input) {
    string text = trim(input);
    if (text.size() < 3 || text.front() != '[' || text.back() != ']')
        throw runtime_error("Missing brackets or values");

    string body = text.substr(1, text.size() - 2);
    if (body.find_first_of("[]") != string::npos)
        throw runtime_error("Only one matrix is allowed here");
    vector<vector<Complex>> parsed;
    size_t start = 0;

    // Split the matrix into rows at semicolons.
    while (true) {
        size_t end = body.find(';', start);
        string rowText = body.substr(start, end == string::npos
                                             ? string::npos : end - start);
        istringstream rowStream(rowText);
        vector<Complex> row;
        string token;

        while (rowStream >> token) {
            if (row.size() >= MAX_SIZE)
                throw runtime_error("Too many columns");
            row.push_back(parseComplex(token));
        }

        if (row.empty() || (!parsed.empty() && row.size() != parsed[0].size()))
            throw runtime_error("Empty or inconsistent row");
        if (parsed.size() >= MAX_SIZE)
            throw runtime_error("Too many rows");
        parsed.push_back(row);

        if (end == string::npos) break;
        start = end + 1;
    }

    Matrix result(static_cast<int>(parsed.size()),
                  static_cast<int>(parsed[0].size()));
    for (int r = 0; r < result.rows(); ++r)
        for (int c = 0; c < result.cols(); ++c)
            result.at(r, c) = parsed[r][c];
    return result;
}

uint64_t parsePower(const string& input) {
    string text = trim(input);
    if (text.empty()) throw runtime_error("Missing exponent");

    size_t start = text[0] == '+' ? 1 : 0;
    if (start == text.size()) throw runtime_error("Missing exponent digits");
    uint64_t value = 0;
    for (size_t k = start; k < text.size(); ++k) {
        if (text[k] < '0' || text[k] > '9')
            throw runtime_error("Exponent must be a positive integer");
        unsigned int digit = static_cast<unsigned int>(text[k] - '0');
        if (value > (numeric_limits<uint64_t>::max() - digit) / 10)
            throw runtime_error("Exponent is too large");
        value = value * 10 + digit;
    }
    if (value == 0) throw runtime_error("Exponent must be positive");
    return value;
}

string formatNumber(double value) {
    if (!isfinite(value)) throw runtime_error("Non-finite result");
    if (value == 0) return "0";  // Includes negative zero.

    ostringstream out;
    out.imbue(locale::classic());
    out << fixed << setprecision(4) << value;
    string result = out.str();

    // Remove the zeros that are not needed: 22.1200 -> 22.12, 15.0000 -> 15
    while (result.back() == '0') result.pop_back();
    if (result.back() == '.') result.pop_back();
    if (result == "-0") return "0";
    return result;
}

string formatComplex(Complex value) {
    checkFinite(value);
    string real = formatNumber(value.real());
    string imagMagnitude = formatNumber(fabs(value.imag()));
    if (imagMagnitude == "0") return real;

    string imaginary = (imagMagnitude == "1" ? "" : imagMagnitude) + string("i");
    if (value.imag() < 0) imaginary = "-" + imaginary;
    else if (real != "0") imaginary = "+" + imaginary;

    return (real == "0" ? "" : real) + imaginary;
}

string formatMatrix(const Matrix& matrix) {
    string result = "[";
    for (int r = 0; r < matrix.rows(); ++r) {
        if (r != 0) result += ";";
        for (int c = 0; c < matrix.cols(); ++c) {
            if (c != 0) result += " ";
            result += formatComplex(matrix.at(r, c));
        }
    }
    return result + "]";
}

// ---------- Basic matrix operations ----------
Matrix identity(int n) {
    Matrix result(n, n);
    for (int k = 0; k < n; ++k) result.at(k, k) = Complex(1, 0);
    return result;
}

Matrix add(const Matrix& a, const Matrix& b) {
    if (!a.sameSize(b)) throw runtime_error("Addition requires equal sizes");
    Matrix result(a.rows(), a.cols());
    for (int r = 0; r < a.rows(); ++r)
        for (int c = 0; c < a.cols(); ++c) {
            result.at(r, c) = a.at(r, c) + b.at(r, c);
            checkFinite(result.at(r, c));
        }
    return result;
}

Matrix subtract(const Matrix& a, const Matrix& b) {
    if (!a.sameSize(b)) throw runtime_error("Subtraction requires equal sizes");
    Matrix result(a.rows(), a.cols());
    for (int r = 0; r < a.rows(); ++r)
        for (int c = 0; c < a.cols(); ++c) {
            result.at(r, c) = a.at(r, c) - b.at(r, c);
            checkFinite(result.at(r, c));
        }
    return result;
}

Matrix multiply(const Matrix& a, const Matrix& b) {
    if (a.cols() != b.rows())
        throw runtime_error("Incompatible multiplication dimensions");
    Matrix result(a.rows(), b.cols());
    for (int r = 0; r < a.rows(); ++r)
        for (int c = 0; c < b.cols(); ++c) {
            Complex sum(0, 0);
            for (int k = 0; k < a.cols(); ++k)
                sum += a.at(r, k) * b.at(k, c);
            checkFinite(sum);
            result.at(r, c) = sum;
        }
    return result;
}

Matrix transpose(const Matrix& a) {
    Matrix result(a.cols(), a.rows());
    for (int r = 0; r < a.rows(); ++r)
        for (int c = 0; c < a.cols(); ++c)
            result.at(c, r) = a.at(r, c);
    // Ordinary transpose: complex numbers are not conjugated.
    return result;
}

Matrix power(const Matrix& a, uint64_t exponent) {
    if (!a.isSquare() || exponent == 0)
        throw runtime_error("Power requires square matrix and positive integer");
    // Exponentiation by squaring avoids exponent repeated multiplications.
    Matrix result = identity(a.rows());
    Matrix base = a;
    while (exponent > 0) {
        if (exponent % 2 == 1) result = multiply(result, base);
        exponent /= 2;
        if (exponent > 0) base = multiply(base, base);
    }
    return result;
}

// ---------- Determinant / inverse (scaled partial pivoting) ----------
vector<double> rowScales(const Matrix& a) {
    vector<double> scales(a.rows(), 0);
    for (int r = 0; r < a.rows(); ++r)
        for (int c = 0; c < a.cols(); ++c)
            scales[r] = max(scales[r], abs(a.at(r, c)));
    return scales;
}

int pivotRow(const Matrix& a, const vector<double>& scales, int col) {
    int best = -1;
    double bestRatio = 0;
    for (int r = col; r < a.rows(); ++r) {
        if (scales[r] == 0) continue;
        double ratio = abs(a.at(r, col)) / scales[r];
        if (ratio > bestRatio) {
            best = r;
            bestRatio = ratio;
        }
    }
    if (bestRatio <= PIVOT_TOLERANCE * a.rows()) return -1;
    return best;
}

Complex determinant(const Matrix& matrix) {
    if (!matrix.isSquare()) throw runtime_error("Determinant requires square matrix");
    Matrix a = matrix;
    int n = a.rows();
    vector<double> scales = rowScales(a);
    Complex result(1, 0);

    // Gaussian elimination makes the matrix upper triangular.
    // The determinant is the diagonal product, adjusted for row swaps.
    for (int k = 0; k < n; ++k) {
        int p = pivotRow(a, scales, k);
        if (p < 0) return Complex(0, 0);

        if (p != k) {
            a.swapRows(p, k);
            swap(scales[p], scales[k]);
            result = -result;
        }

        Complex pivot = a.at(k, k);
        result *= pivot;
        checkFinite(result);

        for (int r = k + 1; r < n; ++r) {
            Complex factor = a.at(r, k) / pivot;
            checkFinite(factor);
            a.at(r, k) = Complex(0, 0);
            for (int c = k + 1; c < n; ++c) {
                a.at(r, c) -= factor * a.at(k, c);
                checkFinite(a.at(r, c));
            }
        }
    }
    return result;
}

Matrix inverse(const Matrix& matrix) {
    if (!matrix.isSquare()) throw runtime_error("Inverse requires square matrix");
    int n = matrix.rows();
    Matrix left = matrix;
    Matrix right = identity(n);
    vector<double> scales = rowScales(left);

    // Gauss-Jordan: applying the same row operations to A and I
    // transforms [A | I] into [I | inverse(A)].
    for (int k = 0; k < n; ++k) {
        int p = pivotRow(left, scales, k);
        if (p < 0) throw runtime_error("Singular matrix");

        if (p != k) {
            left.swapRows(p, k);
            right.swapRows(p, k);
            swap(scales[p], scales[k]);
        }

        Complex pivot = left.at(k, k);
        for (int c = 0; c < n; ++c) {
            left.at(k, c) /= pivot;
            right.at(k, c) /= pivot;
            checkFinite(left.at(k, c));
            checkFinite(right.at(k, c));
        }
        left.at(k, k) = Complex(1, 0);

        for (int r = 0; r < n; ++r) {
            if (r == k) continue;
            Complex factor = left.at(r, k);
            if (factor == Complex(0, 0)) continue;
            for (int c = 0; c < n; ++c) {
                left.at(r, c) -= factor * left.at(k, c);
                right.at(r, c) -= factor * right.at(k, c);
                checkFinite(left.at(r, c));
                checkFinite(right.at(r, c));
            }
            left.at(r, k) = Complex(0, 0);
        }
    }
    return right;
}

Matrix divide(const Matrix& a, const Matrix& b) {
    if (!b.isSquare() || a.cols() != b.rows())
        throw runtime_error("Invalid division dimensions");
    return multiply(a, inverse(b));
}

// ---------- Main program / input dispatch ----------
string readLine(istream& input) {
    string line;
    if (!getline(input, line)) throw runtime_error("Missing input");
    return line;
}

void run(istream& input, ostream& output) {
    try {
        Matrix a = parseMatrix(readLine(input));
        string op = trim(readLine(input));
        if (op.size() != 1) throw runtime_error("Invalid operator");

        string result;
        switch (op[0]) {
            case '+': result = formatMatrix(add(a, parseMatrix(readLine(input)))); break;
            case '-': result = formatMatrix(subtract(a, parseMatrix(readLine(input)))); break;
            case '*': result = formatMatrix(multiply(a, parseMatrix(readLine(input)))); break;
            case '^': result = formatMatrix(power(a, parsePower(readLine(input)))); break;
            case 'T': result = formatMatrix(transpose(a)); break;
            case 'D': result = formatComplex(determinant(a)); break;
            case 'I': result = formatMatrix(inverse(a)); break;
            case '/': result = formatMatrix(divide(a, parseMatrix(readLine(input)))); break;
            default: throw runtime_error("Unknown operator");
        }
        output << result << '\n';
    } catch (const exception&) {
        output << "ERROR\n";
    }
}

// ---------- Several operations in one line ----------
struct Value {
    Matrix matrix;       // a number (the result of D) is kept as 1 x 1
    bool isNumber;
};

class Expression {
private:
    string text;
    size_t pos;
    const Matrix* ans;   // previous result, or nullptr if there is none

    // Next character that is not a space, or '\0' at the end.
    char next() {
        while (pos < text.size() && isspace((unsigned char)text[pos])) pos++;
        return pos < text.size() ? text[pos] : '\0';
    }

    static const Matrix& matrixOf(const Value& v) {
        if (v.isNumber)
            throw runtime_error("D gives a number, so it must be the last step");
        return v.matrix;
    }

    Value parseSum() {                              // + and -
        Value left = parseProduct();
        while (next() == '+' || next() == '-') {
            char op = text[pos++];
            Value right = parseProduct();
            left.matrix = op == '+' ? add(matrixOf(left), matrixOf(right))
                                    : subtract(matrixOf(left), matrixOf(right));
        }
        return left;
    }

    Value parseProduct() {                          // * and /
        Value left = parsePostfix();
        while (next() == '*' || next() == '/') {
            char op = text[pos++];
            Value right = parsePostfix();
            left.matrix = op == '*' ? multiply(matrixOf(left), matrixOf(right))
                                    : divide(matrixOf(left), matrixOf(right));
        }
        return left;
    }

    Value parsePostfix() {                          // ^ T I D
        Value v = parseOperand();
        while (true) {
            char op = next();
            if (op != '^' && op != 'T' && op != 'I' && op != 'D') return v;
            pos++;
            if (op == 'T') v.matrix = transpose(matrixOf(v));
            else if (op == 'I') v.matrix = inverse(matrixOf(v));
            else if (op == 'D') {
                Complex d = determinant(matrixOf(v));
                v.matrix = Matrix(1, 1);
                v.matrix.at(0, 0) = d;
                v.isNumber = true;
            } else {
                next();                             // skip spaces after ^
                size_t start = pos;
                while (pos < text.size() &&
                       (isdigit((unsigned char)text[pos]) || text[pos] == '.' ||
                        (pos == start && (text[pos] == '+' || text[pos] == '-'))))
                    pos++;
                v.matrix = power(matrixOf(v), parsePower(text.substr(start, pos - start)));
            }
        }
    }

    Value parseOperand() {                          // matrix, ans or ( )
        char c = next();
        if (c == '(') {
            pos++;
            Value v = parseSum();
            if (next() != ')') throw runtime_error("Missing )");
            pos++;
            return v;
        }
        if (c == '[') {
            size_t end = text.find(']', pos);
            if (end == string::npos) throw runtime_error("Missing ]");
            Matrix m = parseMatrix(text.substr(pos, end - pos + 1));
            pos = end + 1;
            return {m, false};
        }
        if (text.compare(pos, 3, "ans") == 0) {
            if (ans == nullptr) throw runtime_error("There is no previous result yet");
            pos += 3;
            return {*ans, false};
        }
        throw runtime_error(c == '\0' ? "The calculation is not complete"
                                      : string("Expected a matrix before \"") + c + "\"");
    }

public:
    Expression(const string& t, const Matrix* previous) : text(t), pos(0), ans(previous) {}

    Value evaluate() {
        Value v = parseSum();
        if (next() != '\0')
            throw runtime_error(string("Unexpected \"") + text[pos] + "\"");
        return v;
    }
};

// Calculates, prints the result and keeps a matrix result in ans.
void showResult(const string& text, unique_ptr<Matrix>& ans) {
    Value v = Expression(text, ans.get()).evaluate();
    if (v.isNumber) {
        cout << "Result: " << formatComplex(v.matrix.at(0, 0)) << "\n";
    } else {
        cout << "Result: " << formatMatrix(v.matrix) << "\n";
        ans.reset(new Matrix(v.matrix));
    }
}


#ifndef MATRIX_NO_MAIN
int main() {
    unique_ptr<Matrix> ans;
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        try {
            showResult(line, ans);
        } catch (const exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }
    }
    return 0;
}
#endif