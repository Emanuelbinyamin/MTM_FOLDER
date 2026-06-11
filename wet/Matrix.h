#pragma once
#include <iostream>

#include "Utilities.h"

class Matrix {
    int n; //raws
    int m; //columns
    int *mat;

    static int rowTimesColumn(int i, int j, const Matrix &m1, const Matrix &m2);

public:
    Matrix(int n, int m, int fill = 0);

    Matrix();

    Matrix(const Matrix &matrix);

    Matrix &operator=(const Matrix &matrix); //mat1 = mat2

    ~Matrix();

    int &operator()(int n, int m);

    int operator()(int n, int m) const;

    //if not friend, it would see "cout" as memeber of Matrix class- beacuse its on the left - not good.
    friend std::ostream &operator<<(std::ostream &os, const Matrix &matrix);

    Matrix operator+(const Matrix &other) const;

    Matrix operator-(const Matrix &other) const;

    Matrix operator*(const Matrix &other) const;
};
