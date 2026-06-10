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
