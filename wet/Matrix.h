#pragma once
#include <iostream>

#include "Utilities.h"

class Matrix {
    int n; //raws
    int m; //columns
    int *mat;

public:
    Matrix(int n, int m, int fill = 0);

    Matrix();

    Matrix(const Matrix &matrix);

    Matrix &operator=(const Matrix &matrix); //mat1 = mat2

    ~Matrix();

    int &operator()(int n, int m);

    int operator()(int n, int m) const;

    friend std::ostream &operator<<(std::ostream &os, const Matrix &matrix);

    //if not friend, it would see "cout" as memeber of Matrix class- beacuse its on the left - not good.
};
