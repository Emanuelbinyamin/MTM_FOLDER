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

MataMvidia::~MataMvidia() {
    delete[] frames;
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

Matrix &MataMvidia::operator[](unsigned int index) {
    if (index >= length) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return frames[index];
}

Matrix MataMvidia::operator[](unsigned int index) const {
    if (index >= length) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return frames[index];
}

MataMvidia &MataMvidia::operator+=(const MataMvidia &movie) {
    unsigned int newLength = length + movie.length;
    Matrix *tempFrames = new Matrix[newLength];
    for (unsigned int i = 0; i < length; i++) {
        tempFrames[i] = frames[i];
    }
    for (unsigned int i = length; i < newLength; i++) {
        tempFrames[i] = movie[i - length];
    }
    delete[] frames;
    frames = tempFrames;
    length = newLength;
    return *this;
}

MataMvidia &MataMvidia::operator+=(const Matrix &mat) {
    Matrix *tempFrames = new Matrix[length + 1];
    for (unsigned int i = 0; i < length; i++) {
        tempFrames[i] = frames[i];
    }
    tempFrames[length] = mat;
    delete[] frames;
    frames = tempFrames;
    length++;
    return *this;
}

MataMvidia operator+(const MataMvidia &movie1, const MataMvidia &movie2) {
    MataMvidia tempMovie = movie1;
    return tempMovie += movie2;
}

std::ostream &operator<<(std::ostream &os, const MataMvidia &movie) {
    os << "Movie Name: " << movie.name << std::endl;
    os << "Author: " << movie.director << std::endl << std::endl;
    for (unsigned int i = 0; i < movie.length; i++) {
        os << "Frame " << i << ":" << std::endl;
        os << movie.frames[i] << std::endl << std::endl;
    }
    os << "-----End of Movie-----" << std::endl;
    return os;
}
