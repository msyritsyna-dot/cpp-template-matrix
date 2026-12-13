#include "Matrix.hpp"
#include <ctime>
#include <iostream>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    int size = 0;
    std::cout << "Введите размер квадратных матриц: ";
    if (!(std::cin >> size) || size <= 0) {
        std::cerr << "Ошибка: размер должен быть положительным целым числом.\n";
        return 1;
    }

    Matrix<double>* matrices = new Matrix<double>[size];

    for (int i = 0; i < size; ++i) {
        matrices[i] = Matrix<double>(size);
        matrices[i].fillRandom();
        std::cout << "Матрица " << i + 1 << " (норма = " << matrices[i].norm() << "):\n"
                  << matrices[i] << "\n";
    }

    for (int i = 0; i < size; ++i) {
        matrices[i].square();
        std::cout << "Матрица " << i + 1 << " после возведения в квадрат:\n"
                  << matrices[i] << "\n";
    }

    delete[] matrices;
    return 0;
}
