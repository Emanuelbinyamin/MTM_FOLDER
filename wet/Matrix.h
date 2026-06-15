#pragma once

#include <iostream>
#include "Utilities.h"

class Matrix {
    unsigned int n; //rows
    unsigned int m; //columns
    int *mat;

public:
    Matrix();

    Matrix(unsigned int n, unsigned int m, int fill = 0);

    Matrix(const Matrix &matrix);

    ~Matrix();

    int &operator()(unsigned int i, unsigned int j);

    int operator()(unsigned int i, unsigned int j) const;

    Matrix &operator=(const Matrix &matrix); //mat1 = mat2

    Matrix operator-() const;

    Matrix &operator+=(const Matrix &other);

    Matrix &operator-=(const Matrix &other);

    Matrix &operator*=(const Matrix &other);

    Matrix &operator*=(int scalar);

    bool operator==(const Matrix &other) const;

    Matrix rotateClockwise() const;

    Matrix rotateCounterClockwise() const;

    Matrix transpose() const;

    static double CalcFrobeniusNorm(const Matrix &mat);

    // static int CalcDeterminant(const Matrix &mat);

    //if not friend, it would see "cout" as memeber of Matrix class- beacuse its on the left - not good.
    friend std::ostream &operator<<(std::ostream &os, const Matrix &matrix);
};

Matrix operator+(const Matrix &mat1, const Matrix &mat2);

Matrix operator-(const Matrix &mat1, const Matrix &mat2);

Matrix operator*(const Matrix &mat1, const Matrix &mat2);

Matrix operator*(const Matrix &mat, int scalar);

Matrix operator*(int scalar, const Matrix &mat);

bool operator!=(const Matrix &mat1, const Matrix &mat2);
