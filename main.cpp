// CSE231s Matrix Project
#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <vector>
#include <iostream>
using namespace std;

// Hana Mohamed 2500695 (complex)
// 4 decimal places, then remove extra zeros if i have 4.2000 it makes it 4.2 or 4.0000 it makes it 4 without the point 
string formatNumber(float x) {
    stringstream ss;
    ss << fixed << setprecision(4) << x;
    string s = ss.str();
    while (s[s.size() - 1] == '0')
        s = s.substr(0, s.size() - 1);
    if (s[s.size() - 1] == '.')
        s = s.substr(0, s.size() - 1);
    if (s == "-0")
        s = "0";
    return s;
}

class Complex {
private:
    float re;
    float im;
public:
    Complex(float r = 0, float i = 0) {
        re = r;
        im = i;
    }

    Complex add(Complex o) { return Complex(re + o.re, im + o.im); }
    Complex sub(Complex o) { return Complex(re - o.re, im - o.im); }

    Complex mul(Complex o) {
        float r = re * o.re - im * o.im;
        float i = re * o.im + im * o.re;
        return Complex(r, i);
    }

    Complex div(Complex o) {
        double a = re, b = im, c = o.re, d = o.im;
        double bottom = c * c + d * d;
        float r = (a * c + b * d) / bottom;
        float i = (b * c - a * d) / bottom;
        return Complex(r, i);
    }

    // magnitude of the number
    float size() {
        double a = re, b = im;
        return sqrt(a * a + b * b);
    }

    bool isValid() { return isfinite(re) && isfinite(im); }

    string toString() {
        string a = formatNumber(re);
        string b = formatNumber(im);
        if (b == "0")
            return a;
        string part = b + "i";
        if (b == "1")
            part = "i";
        if (b == "-1")
            part = "-i";
        if (a == "0")
            return part;
        if (part[0] == '-')
            return a + part;
        return a + "+" + part;
    }
};
// Maram Mohamed 2500906 (class ValueParser)
class ValueParser {
public:
    // bte3mel check en el text da raqam wa7ed bas
    bool parseReal(string s, float& value) {
        stringstream ss(s);      // zy cin bas bye2ra men string
        if (!(ss >> value))      // msh rakam aslun
            return false;
        char extra;
        if (ss >> extra)         // fi 7aga zeyada ba3d el rakam, zy 5a
            return false;
        return true;
    }

    // momken yeb2a 5 aw 3i aw -i aw 2+3i
    bool parseComplex(string s, Complex& z) {
        if (s.size() == 0)
            return false;
        float re = 0, im = 0;

        // lw mafeesh i fe el akher yeb2a rakam 3ady
        if (s[s.size() - 1] != 'i') {
            if (!parseReal(s, re))
                return false;
            z = Complex(re, 0);
            return true;
        }

        s = s.substr(0, s.size() - 1);      // shelna el i

        // ndawar 3ala el + aw - ely fel nos
        int split = 0;
        for (int k = 1; k < (int)s.size(); k++) {   // mn 1 3ashan awel sign msh fasel
            if ((s[k] == '+' || s[k] == '-') && s[k - 1] != 'e' && s[k - 1] != 'E')
                split = k;
        }

        // law la2ena sign, ne2sem el rakam etnein
        if (split > 0) {
            if (!parseReal(s.substr(0, split), re))
                return false;
            s = s.substr(split);
        }

        // i lewa7daha ya3ny 1, w -i ya3ny -1
        if (s == "" || s == "+")
            im = 1;
        else if (s == "-")
            im = -1;
        else if (!parseReal(s, im))
            return false;

        z = Complex(re, im);
        return true;
    }

    // el satr lazem yeb2a fih kelma wa7da bas
    bool readWord(string line, string& word) {
        stringstream ss(line);
        if (!(ss >> word))       // satr fady
            return false;
        string extra;
        if (ss >> extra)         // fi kelma tanya
            return false;
        return true;
    }

    // el operator 7arf wa7ed men dol
    bool parseOperator(string line, char& op) {
        string word;
        if (!readWord(line, word) || word.size() != 1)
            return false;
        op = word[0];
        return op == '+' || op == '-' || op == '*' || op == '/' ||
            op == '^' || op == 'T' || op == 'D' || op == 'I';
    }

    // el power lazem raqam sa7ee7 akbar mn zero
    bool parsePower(string line, int& p) {
        string word;
        if (!readWord(line, word) || word.size() > 9)   // aktar mn 9 momken yefa2a3 el int
            return false;
        for (int i = 0; i < (int)word.size(); i++) {
            if (word[i] < '0' || word[i] > '9')         // digits bas
                return false;
        }
        p = atoi(word.c_str());   // string to int
        return p > 0;
    }
};

// Zeina El Metwally 2500305 (class Matrix and reading a matrix)

class Matrix {
private:
    int rows;
    int cols;
    vector< vector<Complex> > data;   // a 2D array
public:
    Matrix(int r = 0, int c = 0) {
        rows = r;
        cols = c;
        data = vector< vector<Complex> >(r, vector<Complex>(c));
    }

    int getRows() { return rows; }
    int getCols() { return cols; }
    Complex get(int r, int c) { return data[r][c]; }
    void set(int r, int c, Complex value) { data[r][c] = value; }

    bool isValid() {
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++)
                if (!data[r][c].isValid())
                    return false;
        return true;
    }

    string toString() {
        string s = "[";
        for (int r = 0; r < rows; r++) {
            if (r > 0)
                s = s + ";";
            for (int c = 0; c < cols; c++) {
                if (c > 0)
                    s = s + " ";
                s = s + data[r][c].toString();
            }
        }
        return s + "]";
    }
};

class MatrixReader {
public:

    bool parseMatrix(string line, Matrix& m) {
        //  spaces 
        while (line.size() > 0 && (line[0] == ' ' || line[0] == '\t'))
            line = line.substr(1);
        while (line.size() > 0 && (line[line.size() - 1] == ' ' || line[line.size() - 1] == '\r' || line[line.size() - 1] == '\t'))
            line = line.substr(0, line.size() - 1);

        if (line.size() < 3 || line[0] != '[' || line[line.size() - 1] != ']')
            return false;

        vector< vector<Complex> > all;
        ValueParser parser;
        string rowText = "";

        for (int i = 1; i < (int)line.size(); i++) {
            if (line[i] == ';' || i == (int)line.size() - 1) {
                // one row 
                stringstream ss(rowText);
                string word;
                vector<Complex> row;
                while (ss >> word) {
                    Complex z;
                    if (!parser.parseComplex(word, z))
                        return false;
                    row.push_back(z);
                }
                if (row.size() == 0 || row.size() > 100)
                    return false;
                if (all.size() > 0 && row.size() != all[0].size())
                    return false;
                all.push_back(row);
                rowText = "";
            }
            else {
                rowText = rowText + line[i];
            }
        }

        if (all.size() > 100)
            return false;

        m = Matrix(all.size(), all[0].size());
        for (int r = 0; r < m.getRows(); r++)
            for (int c = 0; c < m.getCols(); c++)
                m.set(r, c, all[r][c]);
        return true;
    }
};

// Naiyera Ehab 2500747 (add, subtract, transpose, multiply, power)

class MatrixArithmetic {
public:
    //add and subtract condition: the order of matrices must be the same
    bool addMatrices(Matrix a, Matrix b, Matrix& result)
    {
        if (a.getRows() != b.getRows() || a.getCols() != b.getCols())
            return false;
        result = Matrix(a.getRows(), a.getCols());
        for (int r = 0; r < a.getRows(); r++)
            for (int c = 0; c < a.getCols(); c++)
                result.set(r, c, a.get(r, c).add(b.get(r, c)));
        return true;
    }

    bool subtractMatrices(Matrix a, Matrix b, Matrix& result)
    {
        if (a.getRows() != b.getRows() || a.getCols() != b.getCols())
            return false;
        result = Matrix(a.getRows(), a.getCols());
        for (int r = 0; r < a.getRows(); r++)
            for (int c = 0; c < a.getCols(); c++)
                result.set(r, c, a.get(r, c).sub(b.get(r, c)));
        return true;
    }
    //no condition-rows are exchanged with columns and vice versa
    Matrix transposeMatrix(Matrix a)
    {
        Matrix result(a.getCols(), a.getRows());
        for (int r = 0; r < a.getRows(); r++)
            for (int c = 0; c < a.getCols(); c++)
                result.set(c, r, a.get(r, c));
        return result;
    }
    //condition: no of columns of first matrix equals number of rows of second matrix
    bool multiplyMatrices(Matrix a, Matrix b, Matrix& result)
    {
        if (a.getCols() != b.getRows())
            return false;
        result = Matrix(a.getRows(), b.getCols());
        for (int r = 0; r < a.getRows(); r++) {
            for (int c = 0; c < b.getCols(); c++) {
                Complex sum;
                for (int k = 0; k < a.getCols(); k++)
                    sum = sum.add(a.get(r, k).mul(b.get(k, c)));
                result.set(r, c, sum);
            }
        }
        return true;
    }

    // condition: square matrix is required and power should be positive, we also square the matrix to need fewer steps
    bool powerMatrix(Matrix a, int p, Matrix& result)
    {
        if (a.getRows() != a.getCols())
            return false;

        result = Matrix(a.getRows(), a.getCols());   // identity matrix
        for (int i = 0; i < a.getRows(); i++)
            result.set(i, i, Complex(1, 0));

        while (p > 0) {
            if (p % 2 == 1)
                multiplyMatrices(result, a, result);
            p = p / 2;
            if (p > 0)
                multiplyMatrices(a, a, a);
        }
        return true;
    }
};
// Sarah Ahmed Elabasery 2500297  (row operations and determinan)
class RowReducer {
public:
    void swapRows(Matrix& m, int i, int j) {
        for (int c = 0; c < m.getCols(); c++) {
            Complex temp = m.get(i, c);
            m.set(i, c, m.get(j, c));
            m.set(j, c, temp);
        }
    }

    // biggest number in each row
    vector<float> findRowSizes(Matrix m) {
        vector<float> sizes;
        for (int r = 0; r < m.getRows(); r++) {
            float biggest = 0;
            for (int c = 0; c < m.getCols(); c++) {
                if (m.get(r, c).size() > biggest)
                    biggest = m.get(r, c).size();
            }
            sizes.push_back(biggest);
        }
        return sizes;
    }

    // row with the biggest value in this column, -1 if all are zero
    int findPivot(Matrix m, int col, vector<float> sizes) {
        int best = -1;
        float bestValue = 0;
        for (int r = col; r < m.getRows(); r++) {
            float value = m.get(r, col).size();
            // float is not exact, so a very small value means zero
            float limit = m.getRows() * 0.0000001 * sizes[r];
            if (value > limit && value > bestValue) {
                best = r;
                bestValue = value;
            }
        }
        return best;
    }

    // target row = target row - factor * source row
    void subtractRow(Matrix& m, int target, int source, Complex factor) {
        for (int c = 0; c < m.getCols(); c++) {
            Complex part = factor.mul(m.get(source, c));
            m.set(target, c, m.get(target, c).sub(part));
        }
    }

    // make zeros under the diagonal, then multiply the diagonal
    bool determinant(Matrix m, Complex& det) {
        if (m.getRows() != m.getCols())
            return false;

        vector<float> sizes = findRowSizes(m);
        det = Complex(1, 0);

        for (int col = 0; col < m.getRows(); col++) {
            int p = findPivot(m, col, sizes);
            if (p == -1) {
                det = Complex(0, 0);
                return true;
            }
            if (p != col) {
                swapRows(m, p, col);
                float temp = sizes[p];
                sizes[p] = sizes[col];
                sizes[col] = temp;
                det = det.mul(Complex(-1, 0));     // a swap changes the sign
            }
            det = det.mul(m.get(col, col));
            for (int r = col + 1; r < m.getRows(); r++) {
                Complex factor = m.get(r, col).div(m.get(col, col));
                subtractRow(m, r, col, factor);
            }
        }
        return true;
    }
};
// Eman Mohamed 2500097 (inverse and divide)
class InverseSolver {
private:
    MatrixArithmetic math;
    RowReducer reducer;
public:
    // Gauss-Jordan: change m to identity, inv becomes the inverse
    bool inverseMatrix(Matrix m, Matrix& inv) {
        if (m.getRows() != m.getCols())
            return false;
        int n = m.getRows();

        inv = Matrix(n, n);                 // start with identity
        for (int i = 0; i < n; i++)
            inv.set(i, i, Complex(1, 0));

        vector<float> sizes = reducer.findRowSizes(m);

        for (int col = 0; col < n; col++) {
            int p = reducer.findPivot(m, col, sizes);
            if (p == -1)
                return false;               // no inverse

            reducer.swapRows(m, p, col);
            reducer.swapRows(inv, p, col);
            float temp = sizes[p];
            sizes[p] = sizes[col];
            sizes[col] = temp;

            // make the pivot equal 1
            Complex pivot = m.get(col, col);
            for (int c = 0; c < n; c++) {
                m.set(col, c, m.get(col, c).div(pivot));
                inv.set(col, c, inv.get(col, c).div(pivot));
            }

            // make zeros above and below the pivot
            for (int r = 0; r < n; r++) {
                if (r != col) {
                    Complex factor = m.get(r, col);
                    reducer.subtractRow(m, r, col, factor);
                    reducer.subtractRow(inv, r, col, factor);
                }
            }
        }
        return true;
    }

    // A / B = A * inverse of B
    bool divideMatrices(Matrix a, Matrix b, Matrix& result) {
        Matrix inv;
        if (!inverseMatrix(b, inv))
            return false;
        return math.multiplyMatrices(a, inv, result);
    }
};
// main() - Eman Mohamed 2500097

int error() {
    cout << "ERROR" << endl;
    return 0;
}

int main() {
    MatrixReader reader;
    MatrixArithmetic math;
    RowReducer reducer;
    InverseSolver solver;
    string line;
    Matrix a, b, result;
    char op;
    ValueParser parser;

    getline(cin, line);
    if (!reader.parseMatrix(line, a))
        return error();

    getline(cin, line);
    if (!parser.parseOperator(line, op))
        return error();

    if (op == 'D') {
        Complex det;
        if (!reducer.determinant(a, det) || !det.isValid())
            return error();
        cout << det.toString() << endl;
        return 0;
    }

    bool ok = true;

    if (op == 'T') {
        result = math.transposeMatrix(a);
    }
    else if (op == 'I') {
        ok = solver.inverseMatrix(a, result);
    }
    else if (op == '^') {
        int p;
        getline(cin, line);
        if (!parser.parsePower(line, p))
            return error();
        ok = math.powerMatrix(a, p, result);
    }
    else {
        getline(cin, line);
        if (!reader.parseMatrix(line, b))
            return error();
        if (op == '+')
            ok = math.addMatrices(a, b, result);
        if (op == '-')
            ok = math.subtractMatrices(a, b, result);
        if (op == '*')
            ok = math.multiplyMatrices(a, b, result);
        if (op == '/')
            ok = solver.divideMatrices(a, b, result);
    }

    if (!ok || !result.isValid())
        return error();
    cout << result.toString() << endl;
    return 0;
}