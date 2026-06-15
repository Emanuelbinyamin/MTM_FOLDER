#include "MataMvidia.h"

MataMvidia::MataMvidia(const string &name, const string &director, const Matrix *frames, unsigned int length)
    : name(name), director(director), length(length) {
    this->frames = new Matrix[length];
    for (unsigned int i = 0; i < length; i++) {
        this->frames[i] = frames[i];
    }
}

MataMvidia::MataMvidia(const MataMvidia &movie)
    : MataMvidia(movie.name, movie.director, movie.frames, movie.length) {
}

MataMvidia &MataMvidia::operator=(const MataMvidia &movie) {
    if (this == &movie) {
        return *this;
    }
    unsigned int movieLength = movie.length;

    Matrix *tempFrames = new Matrix[movieLength];
    for (unsigned int i = 0; i < movieLength; i++) {
        tempFrames[i] = movie.frames[i];
    }
    delete[] frames;

    frames = tempFrames;
    name = movie.name;
    director = movie.director;
    length = movieLength;

    return *this;
}

