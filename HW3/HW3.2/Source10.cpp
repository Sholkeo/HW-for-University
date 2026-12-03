#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

class Matrix {
private:
	int rows;
	int cols;
	int* data;

	static int countMatrix;
public:
	Matrix() { rows = 0; cols = 0; data = nullptr; countMatrix++; }
	Matrix(int rows, int cols) { this->rows = rows; this->cols = cols; data = new int[rows * cols](); countMatrix++; }
	Matrix(const Matrix& other) { rows = other.rows; cols = other.cols; data = new int[rows * cols]; for (int i = 0; i < rows * cols; i++) { data[i] = other.data[i]; } countMatrix++; }
	virtual ~Matrix() {}

	Matrix operator=(const Matrix& other) {
		if (this != &other) {
			rows = other.rows;
			cols = other.cols;

			data = new int[rows * cols];
			for (int i = 0; i < rows * cols;i++) {
				data[i] = other.data[i];
			}
		}

		return *this;
	}

	Matrix operator+(const Matrix& other) const {
		if (rows != other.rows || cols != other.cols) {
			throw invalid_argument("Matrix not same");
		} 
		Matrix result(rows, cols);

		for (int i = 0; i < rows*cols; i++) {
			result.data[i] = data[i] + other.data[i];
		}
		return result;
		countMatrix++;
	}

	Matrix operator*(const Matrix& other) const {
		if (cols != other.rows) {
			throw invalid_argument("Cannot multiply matrix");
		}

		Matrix result(rows, other.cols);

		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < other.cols; j++) {
				result[i][j] = 0;

				for (int k = 0; k < cols; k++) {
					result[i][j] += data[i * cols + k] * other.data[k * other.cols + j];
				}
			}
		}

		return result;
		countMatrix++;
	}

	class RowProxy {
	private:
		int* row;
	public:
		RowProxy(int* row) {
			this->row = row;
		}
		int& operator[](int col) {
			return row[col];
		}
	};

	RowProxy operator[](int row) {
		return RowProxy(data + row * cols);
	}

	static int getCountMatrix() { return countMatrix; }
};

int Matrix::countMatrix = 0;

int main() {

}