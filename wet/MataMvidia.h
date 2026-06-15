#pragma once

#include <iostream>
#include <Matrix.h>
#include "Utilities.h"

using std::string;

class MataMvidia {
    string name; // movie name
    string director; // movie director
    Matrix *frames; // movie frames
    unsigned int length; // number of frames

public:
    MataMvidia(const string& name, const string& director,const Matrix *frames, unsigned int length);

    MataMvidia(const MataMvidia& movie);

    MataMvidia &operator=(const MataMvidia& movie);


};
