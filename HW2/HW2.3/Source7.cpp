#include <iostream>
#include <exception>
using namespace std;

class Matrix {
private:
    int rows;
    int cols;
    int** data;

public:
    Matrix() :rows(1), cols(1) {
        data = new int* [rows];
        for (int i = 0; i < rows; i++) {
            data[i] = new int[cols]();
        }
    }

    Matrix(int r, int c) : rows(r), cols(c) {
        if (r <= 0 || c <= 0) {
            throw invalid_argument("Not correct value");
        }
        data = new int* [rows];
        for (int i = 0; i < rows; i++) {
            data[i] = new int[cols]();
        }
    }

    Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
        data = new int* [rows];
        for (int i = 0; i < rows; i++) {
            data[i] = new int[cols];
            for (int j = 0;j < cols;j++) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this;
        for (int i = 0; i < rows; i++) {
            delete[] data[i];
        }
        delete[] data;

        rows = other.rows;
        cols = other.cols;
        data = new int* [rows];
        for (int i = 0; i < rows; i++) {
            data[i] = new int[cols];
            for (int j = 0; j < cols; j++) {
                data[i][j] = other.data[i][j];
            }
        }
        return *this;
    }

    ~Matrix() {
        for (int i = 0; i < rows; i++) {
            delete[] data[i];
        }
        delete[] data;
    }


    int getRows() const { return rows; }
    int getCols() const { return cols; }

    int getElement(int r, int c) const {
        if (r < 0 || c < 0 || r >= rows || c >= cols) {
            throw invalid_argument("Not correct value");
        }
        return data[r][c];
    }

    void setElement(int r, int c, int value) {
        if (r < 0 || c < 0 || r >= rows || c >= cols) {
            throw invalid_argument("Not correct value");
        }
        data[r][c] = value;
    }

    int* operator[](int row) {
        if (row < 0 || row >= rows) {
            throw out_of_range("Row out of range");
        }
        return data[row];
    }

    const int* operator[](int row) const {
        if (row < 0 || row >= rows) {
            throw out_of_range("Row out of range");
        }
        return data[row];
    }

    operator bool() const {
        return rows > 0 && cols > 0 && data != nullptr;
    }

    friend Matrix operator+(const Matrix& a, const Matrix& b) {
        if (a.rows != b.rows || a.cols != b.cols) {
            throw invalid_argument("Matrix sizes must match for addition");
        }

        Matrix result(a.rows, a.cols);
        for (int i = 0; i < a.rows; i++) {
            for (int j = 0; j < a.cols; j++) {
                result.data[i][j] = a.data[i][j] + b.data[i][j];
            }
        }
        return result;
    }

    friend Matrix operator*(const Matrix& m, int scalar) {
        Matrix result(m.rows, m.cols);
        for (int i = 0; i < m.rows; i++) {
            for (int j = 0; j < m.cols; j++) {
                result.data[i][j] = m.data[i][j] * scalar;
            }
        }
        return result;
    }

    friend Matrix operator*(int scalar, const Matrix& m) {
        return m * scalar;
    }

};

int main() {
    try {
        Matrix a(2, 3);
        Matrix b(2, 3);

        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                a.setElement(i, j, i + j);
                b.setElement(i, j, (i + 1) * 10);
            }
        }

        cout << "Matrix a:" << endl;
        for (int i = 0; i < a.getRows(); i++) {
            for (int j = 0; j < a.getCols(); j++) cout << a[i][j] << " "; 
            cout << endl;
        }

        Matrix sum = a + b;
        cout << "\nSum a + b:" << endl;
        for (int i = 0; i < sum.getRows(); i++) {
            for (int j = 0; j < sum.getCols(); j++) cout << sum[i][j] << " ";
            cout << endl;
        }

        Matrix scaled = a * 10;
        cout << "\nScaled a * 10:" << endl;
        for (int i = 0; i < scaled.getRows(); i++) {
            for (int j = 0; j < scaled.getCols(); j++) cout << scaled[i][j] << " ";
            cout << endl;
        }

        if (sum) {
            cout << "\nsum is not empty (bool = true)" << endl;
        }

        Matrix c(1, 1);
        c = a; 
        cout << "c = a, c[0][0] = " << c[0][0] << endl;

    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}