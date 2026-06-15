#include "Matrix.h"
#include <cmath>
#include <memory>

Matrix::Matrix() : n(0), m(0), mat(nullptr) {
}

Matrix::Matrix(unsigned int n, unsigned int m, int fill) : n(n), m(m) {
    if (n == 0 || m == 0) {
        this->n = 0;
        this->m = 0;
        this->mat = nullptr;
        return;
    }
    unsigned int size = n * m;
    mat = new int[size];
    for (unsigned int i = 0; i < size; i++) {
        mat[i] = fill;
    }
}

Matrix::Matrix(const Matrix &matrix) : n(matrix.n), m(matrix.m) {
    unsigned int size = n * m;
    mat = new int[size];
    for (unsigned int i = 0; i < size; i++) {
        mat[i] = matrix.mat[i];
    }
}

Matrix::~Matrix() {
    delete[] mat;
}

int &Matrix::operator()(unsigned int i, unsigned int j) {
    if (i >= n || j >= m) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return mat[i * m + j];
}

int Matrix::operator()(unsigned int i, unsigned int j) const {
    if (i >= n || j >= m) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return mat[i * m + j];
}

Matrix &Matrix::operator=(const Matrix &matrix) {
    if (this == &matrix) {
        return *this;
    }
    unsigned int size = matrix.n * matrix.m;
    int *tempMat = nullptr;

    if (size > 0) {
        tempMat = new int[size];
        for (unsigned int i = 0; i < size; i++) {
            tempMat[i] = matrix.mat[i];
        }
    }
    delete[] mat;
    mat = tempMat;

    n = matrix.n;
    m = matrix.m;

    return *this;
}

Matrix Matrix::operator-() const {
    Matrix opposite(n, m);
    for (unsigned int i = 0; i < n * m; i++) {
        opposite.mat[i] = -mat[i];
    }
    return opposite;
}

Matrix &Matrix::operator+=(const Matrix &other) {
    if (n != other.n || m != other.m) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    for (unsigned int i = 0; i < n * m; i++) {
        mat[i] += other.mat[i];
    }
    return *this;
}

Matrix &Matrix::operator-=(const Matrix &other) {
    if (n != other.n || m != other.m) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    for (unsigned int i = 0; i < n * m; i++) {
        mat[i] -= other.mat[i];
    }
    return *this;
}

Matrix &Matrix::operator*=(const Matrix &other) {
    if (m != other.n) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix temp(n, other.m);
    for (unsigned int i = 0; i < n; i++) {
        for (unsigned int j = 0; j < other.m; j++) {
            int sum = 0;
            for (unsigned int k = 0; k < m; k++) {
                sum += mat[i * m + k] * other.mat[other.m * k + j];
            }
            temp.mat[i * other.m + j] = sum;
        }
    }
    *this = temp;
    return *this;
}

Matrix &Matrix::operator*=(int scalar) {
    for (unsigned int i = 0; i < n * m; i++) {
        mat[i] *= scalar;
    }
    return *this;
}

Matrix operator+(const Matrix &mat1, const Matrix &mat2) {
    Matrix sumMat(mat1);
    sumMat += mat2;
    return sumMat;
}

Matrix operator-(const Matrix &mat1, const Matrix &mat2) {
    Matrix differenceMat(mat1);
    differenceMat -= mat2;
    return differenceMat;
}

Matrix operator*(const Matrix &mat1, const Matrix &mat2) {
    Matrix multiplicationMat(mat1);
    multiplicationMat *= mat2;
    return multiplicationMat;
}

Matrix operator*(const Matrix &mat, int scalar) {
    Matrix scalarMultiplicationMat(mat);
    scalarMultiplicationMat *= scalar;
    return scalarMultiplicationMat;
}

Matrix operator*(int scalar, const Matrix &mat) {
    return mat * scalar;
}

bool Matrix::operator==(const Matrix &other) const {
    if (n != other.n || m != other.m) {
        return false;
    }
    for (unsigned int i = 0; i < m * n; i++) {
        if (mat[i] != other.mat[i]) {
            return false;
        }
    }
    return true;
}

bool operator!=(const Matrix &mat1, const Matrix &mat2) {
    return !(mat1 == mat2);
}

Matrix Matrix::rotateClockwise() const {
    if (n == 0 && m == 0) {
        return *this;
    }
    Matrix rotatedMatrix = Matrix(m, n);
    int position = 0;
    for (unsigned int i = 0; i < m; i++) {
        for (int j = n - 1; j >= 0; j--) {
            rotatedMatrix.mat[position] = mat[j * m + i];
            position++;
        }
    }
    return rotatedMatrix;
}

Matrix Matrix::rotateCounterClockwise() const {
    if (n == 0 && m == 0) {
        return *this;
    }
    Matrix counterRotatedMatrix = Matrix(m, n);
    int position = 0;
    for (int i = m - 1; i >= 0; i--) {
        for (unsigned int j = 0; j < n; j++) {
            counterRotatedMatrix.mat[position] = mat[j * m + i];
            position++;
        }
    }
    return counterRotatedMatrix;
}

Matrix Matrix::transpose() const {
    if (n == 0 && m == 0) {
        return *this;
    }
    Matrix transposeMatrix = Matrix(m, n);
    for (unsigned int i = 0; i < n; i++) {
        for (unsigned int j = 0; j < m; j++) {
            transposeMatrix.mat[j * n + i] = mat[i * m + j];
        }
    }
    return transposeMatrix;
}

double Matrix::CalcFrobeniusNorm(const Matrix &mat) {
    double sum = 0.0;
    // sums all elements of the matrix squared
    for (unsigned int i = 0; i < mat.m * mat.n; i++) {
        double val = mat.mat[i];
        sum += val * val;
    }
    return std::sqrt(sum);
}

// int CalcDeterminantHelper() {
//
// }
//
// int Matrix::CalcDeterminant(const Matrix &mat) {
//     if (mat.n != mat.m) {
//         exitWithError(MatamErrorType::NotSquareMatrix);
//     }
//     if (mat.n == 0) {
//         return 0;
//     }
//     if (mat.n == 1) {
//         return mat.mat[0];
//     }
//
// }

std::ostream &operator<<(std::ostream &os, const Matrix &matrix) {
    for (unsigned int i = 0; i < matrix.n; i++) {
        os << "|";
        for (unsigned int j = 0; j < matrix.m; j++) {
            os << matrix.mat[i * matrix.m + j];
            os << "|";
        }
        os << std::endl;
    }
    return os;
}
