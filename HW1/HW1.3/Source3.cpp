#include <iostream>
#include <stdexcept>
using namespace std;

class Matrix {
private:
	int rows;
	int cols;
	int** data;
public:
	Matrix(int r, int c) :rows(r), cols(c) {
		if (r <= 0 || c <= 0) {
			throw invalid_argument("Matrix size must be bigger than 0");

		}

		data = new int* [rows];
		for (int i = 0; i < rows; i++) {
			data[i] = new int[cols];
			for (int j = 0; j < cols; j++) {
				data[i][j] = 0;
			}
		}
	}

	Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
		data = new int* [rows];
		for (int i = 0; i < rows; i++) {
			data[i] = new int[cols];
			for (int j = 0; j < cols; j++) {
				data[i][j] = other.data[i][j];
			}
		}
	}

	~Matrix() {
		for (int i = 0; i < rows;i++) {
			delete[] data[i];
		}
		delete[] data;
	}

	int getElement(int r, int c) const {
		if (r<0 || r>= rows || c<0 || c>= cols) {
			throw invalid_argument("Index out of range");
		}
		return data[r][c];
	}

	void setElement(int r, int c, int value) {
		if (r<0 || r> rows || c<0 || c> cols) {
			throw invalid_argument("Index out of range");
		}
		data[r][c] = value;
	}

	int getRows() const { return rows; }
	int getCols() const { return cols; }

	void showMatrix() const {
		for (int i = 0; i < rows;i++) {
			for (int j = 0; j < cols; j++) {
				cout << data[i][j] << " ";
			}
			cout << endl;
		}
	}

	friend class MatrixOperations;
};

class MatrixOperations {
public:	
	static Matrix add(const Matrix& a, const Matrix& b) {
		if (a.rows != b.rows || a.cols != b.cols) {
			throw invalid_argument("Different size of matrix");
		}

		Matrix result(a.rows, a.cols);
		for (int i = 0; i < a.rows; i++) {
			for (int j = 0; j < a.cols; j++) {
				result.data[i][j] = a.data[i][j] + b.data[i][j];
			}
		}
		return result;
	}

	static Matrix multiply(const Matrix& a, const Matrix& b) {
		if (a.cols != b.rows) {
			throw invalid_argument("Rows in first matrix not equal cols in second matrix");
		}

		Matrix result(a.rows, b.cols); 
		for (int i = 0; i < a.rows; i++) {
			for (int j = 0; j < b.cols; j++) {
				int sum = 0;
				for (int k = 0; k < a.cols; k++) {
					sum += a.data[i][k] * b.data[k][j];
				}
				result.data[i][j] = sum;
			}
		}
		return result;
	}
};

int main() {
	try {
		Matrix m1(2, 3);
		Matrix m2(2, 3);

		m1.setElement(0, 0, 1); m1.setElement(0, 1, 2); m1.setElement(0, 2, 3);
		m1.setElement(1, 0, 4); m1.setElement(1, 1, 5); m1.setElement(1, 2, 6);

		m2.setElement(0, 0, 7); m2.setElement(0, 1, 8); m2.setElement(0, 2, 9);
		m2.setElement(1, 0, 1); m2.setElement(1, 1, 2); m2.setElement(1, 2, 3);

		cout << "Matrix 1" << endl;
		m1.showMatrix();

		cout << "Matrix 2" << endl;
		m2.showMatrix();
		
		Matrix m3 = m1;
		cout << "\nCopy m1(m3)" << endl;
		m3.showMatrix();

		Matrix sum = MatrixOperations::add(m1, m2);
		cout << "Sum:"<< endl;
		sum.showMatrix();

		Matrix m4(3, 2);
		m4.setElement(0, 0, 1); m4.setElement(0, 1, 2);
		m4.setElement(1, 0, 3); m4.setElement(1, 1, 4);
		m4.setElement(2, 0, 5); m4.setElement(2, 1, 6);

		Matrix mult = MatrixOperations::multiply(m1, m4);
		cout << "\nMultiply m1xm4:" << endl;
		mult.showMatrix();

		cout << "\nTry to get elemnet (5, 5):" << endl;
		m1.getElement(5, 5);
	}
	catch (const exception& e) {
		cout << "Error" << e.what() << endl;
	}
	return 0;
}