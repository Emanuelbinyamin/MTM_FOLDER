#pragma once

#include <iostream>
#include "Matrix.h"
#include <string>
#include "Utilities.h"

using std::string;

class MataMvidia {
    string name; // movie name
    string director; // movie director
    Matrix *frames; // movie frames
    unsigned int length; // number of frames

public:
    MataMvidia(const string &name, const string &director, const Matrix *frames, unsigned int length);

    MataMvidia(const MataMvidia &movie);

    ~MataMvidia();

    MataMvidia &operator=(const MataMvidia &movie);

    Matrix &operator[](unsigned int index);

    Matrix operator[](unsigned int index) const;

    MataMvidia &operator+=(const MataMvidia &movie);

    MataMvidia &operator+=(const Matrix &mat);

    friend std::ostream &operator<<(std::ostream &os, const MataMvidia &movie);
};

MataMvidia operator+(const MataMvidia &movie1, const MataMvidia &movie2);
