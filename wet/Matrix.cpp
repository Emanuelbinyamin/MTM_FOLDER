#include "Matrix.h"

Matrix::Matrix(int n, int m, int fill) : n(n), m(m) {
    int size = n * m;
    if (size > 0) {
        mat = new int[size];
        for (int i = 0; i < size; i++) {
            mat[i] = fill;
        }
    } else {
        mat = nullptr;
    }
}

Matrix::Matrix() : n(0), m(0), mat(nullptr) {
}

Matrix::Matrix(const Matrix &matrix) : n(matrix.n), m(matrix.m) {
    int size = n * m;
    if (size > 0) {
        mat = new int[size];
        for (int i = 0; i < size; i++) {
            mat[i] = matrix.mat[i];
        }
    } else {
        mat = nullptr;
    }
}

Matrix &Matrix::operator=(const Matrix &matrix) {
    if (this == &matrix) {
        return *this;
    }
    int size = matrix.n * matrix.m;
    int *tempMat = nullptr;

    if (size > 0) {
        tempMat = new int[size];
        for (int i = 0; i < size; i++) {
            tempMat[i] = matrix.mat[i];
        }
    }
    delete[] mat;
    mat = tempMat;

    n = matrix.n;
    m = matrix.m;

    return *this;
}

Matrix::~Matrix() {
    delete[] mat;
}

int &Matrix::operator()(int i, int j) {
    if (i >= n || i < 0 || j >= m || j < 0) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return mat[i * m + j];
}

int Matrix::operator()(int i, int j) const {
    if (i >= n || i < 0 || j >= m || j < 0) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return mat[i * m + j];
}

std::ostream &operator<<(std::ostream &os, const Matrix &matrix) {
    for (int i = 0; i < matrix.n; i++) {
        os << "|";
        for (int j = 0; j < matrix.m; j++) {
            os << matrix.mat[i * matrix.m + j];
            os << "|";
        }
        os << std::endl;
    }
    return os;
}

Matrix Matrix::operator+(const Matrix &other) const {
    if (m != other.m || n != other.n) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix return_mat(*this);
    int size = n * m;
    for (int i = 0; i < size; i++) {
        return_mat.mat[i] += other.mat[i];
    }
    return return_mat;
}

Matrix Matrix::operator-(const Matrix &other) const {
    if (m != other.m || n != other.n) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix return_mat(*this);
    int size = n * m;
    for (int i = 0; i < size; i++) {
        return_mat.mat[i] -= other.mat[i];
    }
    return return_mat;
}

int Matrix::rowTimesColumn(int i, int j, const Matrix &m1, const Matrix &m2) {
    int sum = 0;
    for (int k = 0; k < m1.m; k++) {
        sum += m1.mat[i * m1.m + k] * m2.mat[m2.m * k + j];
    }
    return sum;
}

Matrix Matrix::operator*(const Matrix &other) const {
    if (m != other.n) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix return_mat(n, other.m);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < other.m; j++) {
            return_mat.mat[i * other.m + j] = rowTimesColumn(i, j, *this, other);
        }
    }
    return return_mat;
}
