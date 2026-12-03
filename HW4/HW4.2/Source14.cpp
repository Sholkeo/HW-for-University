#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

namespace MathLib {

    class MatrixException : public exception {
    protected:
        string message;
    public:
        explicit MatrixException(const string& msg) : message(msg) {}
        const char* what() const noexcept override {
            return message.c_str();
        }
    };

    class IndexOutOfBoundsException : public MatrixException {
    public:
        IndexOutOfBoundsException(int row, int col, int rows, int cols)
            : MatrixException("Out of range [" + to_string(row) + "][" + to_string(col) +
                "], matrix size " + to_string(rows) + "x" + to_string(cols)) {
        }
    };

    class SizeMismatchException : public MatrixException {
    public:
        SizeMismatchException(const string& op)
            : MatrixException("Not correct matrix sizes for operation: " + op) {
        }
    };

    class Matrix {
    private:
        int** data;
        int rows;
        int cols;
        static int objectCount;

    public:
        class Iterator {
        private:
            Matrix* matrix;
            int currentRow;
            int currentCol;
        public:
            Iterator(Matrix* m, int r = 0, int c = 0) : matrix(m), currentRow(r), currentCol(c) {}

            int& operator*() { return (*matrix)(currentRow, currentCol); }

            Iterator& operator++() {
                ++currentCol;
                if (currentCol >= matrix->cols) {
                    currentCol = 0;
                    ++currentRow;
                }
                return *this;
            }

            Iterator operator++(int) {
                Iterator temp = *this;
                ++(*this);
                return temp;
            }

            bool operator!=(const Iterator& other) const {
                return currentRow != other.currentRow || currentCol != other.currentCol;
            }

            bool operator==(const Iterator& other) const { return !(*this != other); }
        };

        Matrix() : data(nullptr), rows(0), cols(0) { objectCount++; }

        Matrix(int r, int c) : rows(r), cols(c) {
            if (r <= 0 || c <= 0) throw MatrixException("Size must be > 0");
            data = new int* [rows];
            for (int i = 0; i < rows; i++) data[i] = new int[cols]();
            objectCount++;
        }

        Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
            data = new int* [rows];
            for (int i = 0; i < rows; i++) {
                data[i] = new int[cols];
                for (int j = 0; j < cols; j++) data[i][j] = other.data[i][j];
            }
            objectCount++;
        }

        ~Matrix() {
            if (data != nullptr) {
                for (int i = 0; i < rows; ++i) delete[] data[i];
                delete[] data;
            }
            objectCount--;
        }

        Matrix& operator=(const Matrix& other) {
            if (this == &other) return *this;
            if (data != nullptr) {
                for (int i = 0; i < rows; i++) delete[] data[i];
                delete[] data;
            }
            this->rows = other.rows;
            this->cols = other.cols;
            data = new int* [rows];
            for (int i = 0; i < rows; i++) {
                data[i] = new int[cols];
                for (int j = 0; j < cols; ++j) {
                    data[i][j] = other.data[i][j];
                }
            }
            return *this;
        }

        int& operator()(int row, int col) {
            if (row < 0 || row >= rows || col < 0 || col >= cols)
                throw IndexOutOfBoundsException(row, col, rows, cols);
            return data[row][col];
        }

        int operator()(int row, int col) const {
            if (row < 0 || row >= rows || col < 0 || col >= cols)
                throw IndexOutOfBoundsException(row, col, rows, cols);
            return data[row][col];
        }

        Matrix operator+(const Matrix& other) const {
            if (this->rows != other.rows || this->cols != other.cols)
                throw SizeMismatchException("sum");
            Matrix result(rows, cols);
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    result(i, j) = this->data[i][j] + other.data[i][j];
            return result;
        }

        Matrix operator*(const Matrix& other) const {
            if (this->cols != other.rows) throw SizeMismatchException("multiply");
            Matrix result(this->rows, other.cols);
            for (int i = 0; i < this->rows; i++) {
                for (int j = 0; j < other.cols; j++) {
                    int sum = 0;
                    for (int k = 0; k < this->cols; ++k)
                        sum += this->data[i][k] * other.data[k][j];
                    result(i, j) = sum;
                }
            }
            return result;
        }

        Iterator begin() { return Iterator(this, 0, 0); }
        Iterator end() { return Iterator(this, rows, 0); }

        int getRows() const { return rows; }
        int getCols() const { return cols; }
        static int getObjectCount() { return objectCount; }

        friend ostream& operator<<(ostream& os, const Matrix& m);
    };

    int Matrix::objectCount = 0;

    ostream& operator<<(ostream& os, const Matrix& m) {
        for (int i = 0; i < m.rows; ++i) {
            for (int j = 0; j < m.cols; ++j) {
                os << m.data[i][j] << "\t";
            }
            os << endl;
        }
        return os;
    }

}

int main() {
    using namespace MathLib;

    try {
        Matrix A(2, 3);
        A(0, 0) = 1; A(0, 1) = 2; A(0, 2) = 3;
        A(1, 0) = 4; A(1, 1) = 5; A(1, 2) = 6;

        Matrix B(2, 3);
        B(0, 0) = 7; B(0, 1) = 8; B(0, 2) = 9;
        B(1, 0) = 1; B(1, 1) = 2; B(1, 2) = 3;

        cout << "Matrix A:\n" << A << endl;
        cout << "Matrix B:\n" << B << endl;

        Matrix C = A + B;
        cout << "A + B =\n" << C << endl;

        Matrix D(3, 2);
        D(0, 0) = 1; D(0, 1) = 2;
        D(1, 0) = 3; D(1, 1) = 4;
        D(2, 0) = 5; D(2, 1) = 6;

        Matrix E = A * D;
        cout << "A * D =\n" << E << endl;

        Matrix F = A;
        Matrix G;
        G = B;
        cout << "Copy of A (F):\n" << F << endl;

        cout << "Iterator A: ";
        for (Matrix::Iterator it = A.begin(); it != A.end(); it++) {
            std::cout << *it << " ";
        }
        cout << endl;

        cout << "Now alive objects of Matrix: " << Matrix::getObjectCount() << endl;

        cout << "Matrix A(5, 5)..." << endl;
        cout << A(5, 5) << endl;
    }
    catch (const IndexOutOfBoundsException& e) {
        cout << "\nCaught IndexOutOfBoundsException: " << e.what() << endl;
    }
    catch (const SizeMismatchException& e) {
        cout << "\nCaught SizeMismatchException: " << e.what() << endl;
    }
    catch (const MatrixException& e) {
        cout << "\nCaught MatrixException: " << e.what() << endl;
    }
    catch (const std::exception& e) {
        cout << "\nCaught std::exception: " << e.what() << endl;
    }

    cout << "After destruct all objects: " << MathLib::Matrix::getObjectCount() << endl;
    return 0;
}