#pragma once

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

template <typename T>
class Matrix {
private:
    int size;
    T** data;

public:
    Matrix();
    explicit Matrix(int n);
    Matrix(const Matrix& other);
    ~Matrix();

    void fillRandom(int maxVal = 10);
    int getSize() const { return size; }

    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix& operator=(const Matrix& other);

    double norm() const;
    void square();

    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const Matrix<U>& matrix);
};

template <typename T>
Matrix<T>::Matrix() : size(0), data(nullptr) {}

template <typename T>
Matrix<T>::Matrix(int n) : size(n), data(nullptr) {
    if (n < 0) {
        throw std::invalid_argument("Размер матрицы не может быть отрицательным");
    }
    if (size > 0) {
        data = new T*[size];
        for (int i = 0; i < size; ++i) {
            data[i] = new T[size]();
        }
    }
}

template <typename T>
Matrix<T>::Matrix(const Matrix& other) : size(other.size), data(nullptr) {
    if (size > 0) {
        data = new T*[size];
        for (int i = 0; i < size; ++i) {
            data[i] = new T[size];
            for (int j = 0; j < size; ++j) {
                data[i][j] = other.data[i][j];
            }
        }
    }
}

template <typename T>
Matrix<T>::~Matrix() {
    for (int i = 0; i < size; ++i) {
        delete[] data[i];
    }
    delete[] data;
}

template <typename T>
void Matrix<T>::fillRandom(int maxVal) {
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            data[i][j] = static_cast<T>(std::rand() % maxVal);
        }
    }
}

template <typename T>
Matrix<T> Matrix<T>::operator+(const Matrix& other) const {
    if (size != other.size) {
        throw std::invalid_argument("Размеры матриц должны совпадать для сложения");
    }
    Matrix result(size);
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::operator-(const Matrix& other) const {
    if (size != other.size) {
        throw std::invalid_argument("Размеры матриц должны совпадать для вычитания");
    }
    Matrix result(size);
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            result.data[i][j] = data[i][j] - other.data[i][j];
        }
    }
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::operator*(const Matrix& other) const {
    if (size != other.size) {
        throw std::invalid_argument("Размеры матриц должны совпадать для умножения");
    }
    Matrix result(size);
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            result.data[i][j] = 0;
            for (int k = 0; k < size; ++k) {
                result.data[i][j] += data[i][k] * other.data[k][j];
            }
        }
    }
    return result;
}

template <typename T>
double Matrix<T>::norm() const {
    double sum = 0.0;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            sum += static_cast<double>(data[i][j]) * static_cast<double>(data[i][j]);
        }
    }
    return std::sqrt(sum);
}

template <typename T>
void Matrix<T>::square() {
    *this = (*this) * (*this);
}

template <typename T>
Matrix<T>& Matrix<T>::operator=(const Matrix& other) {
    if (this != &other) {
        for (int i = 0; i < size; ++i) {
            delete[] data[i];
        }
        delete[] data;

        size = other.size;
        if (size > 0) {
            data = new T*[size];
            for (int i = 0; i < size; ++i) {
                data[i] = new T[size];
                for (int j = 0; j < size; ++j) {
                    data[i][j] = other.data[i][j];
                }
            }
        } else {
            data = nullptr;
        }
    }
    return *this;
}

template <typename U>
std::ostream& operator<<(std::ostream& os, const Matrix<U>& matrix) {
    for (int i = 0; i < matrix.size; ++i) {
        for (int j = 0; j < matrix.size; ++j) {
            os << matrix.data[i][j] << " ";
        }
        os << "\n";
    }
    return os;
}
