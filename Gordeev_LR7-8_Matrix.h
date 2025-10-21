#ifndef GORDEEV_LR7_8_MATRIX_H
#define GORDEEV_LR7_8_MATRIX_H

#include <array>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <iomanip> // Для setw
#include <numeric> // Для std::iota
#include <limits> // Для numeric_limits

// Forward declaration для дружественных функций
template<typename T, size_t Rows, size_t Cols>
class Matrix;

template<typename T, size_t Rows, size_t Cols>
std::ostream& operator<<(std::ostream& os, const Matrix<T, Rows, Cols>& matrix);

template<typename T, size_t Rows, size_t Cols>
std::istream& operator>>(std::istream& is, Matrix<T, Rows, Cols>& matrix);


template<typename T, size_t Rows, size_t Cols>
class Matrix {
private:
    std::array<std::array<T, Cols>, Rows> data;

public:
    // Поля класса (размеры)
    static constexpr size_t rows_static = Rows; // Используем static constexpr для доступа без объекта
    static constexpr size_t cols_static = Cols;

    // Конструкторы
    Matrix(); // По умолчанию (нулевая матрица)
    Matrix(const std::array<std::array<T, Cols>, Rows>& inputData); // Параметризованный
    Matrix(const Matrix& other); // Копирования
    Matrix(Matrix&& other) noexcept; // Перемещения

    // Конструктор преобразования (из Matrix<U, R, C> в Matrix<T, R, C>)
    template<typename U>
    explicit Matrix(const Matrix<U, Rows, Cols>& other);

    // Деструктор
    ~Matrix() = default;

    // Методы get/set
    T get(size_t i, size_t j) const;
    void set(size_t i, size_t j, T value);

    // Прототипы public-методов
    void print() const; // Вывод матрицы
    Matrix transpose() const; // Транспонирование
    bool isSquare() const; // Проверка на квадратность
    void fill(T value); // Заполнение одним значением

    // Перегруженные операции
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const; // Матричное умножение

    Matrix& operator+=(const Matrix& other);
    Matrix& operator-=(const Matrix& other);
    Matrix& operator*=(const Matrix& other); // Матричное умножение с присваиванием

    Matrix& operator++(); // Префиксный инкремент
    Matrix operator++(int); // Постфиксный инкремент
    Matrix& operator--(); // Префиксный декремент
    Matrix operator--(int); // Постфиксный декремент

    Matrix& operator=(const Matrix& other); // Присваивание
    Matrix& operator=(Matrix&& other) noexcept; // Присваивание перемещением

    // Операторы сравнения
    bool operator==(const Matrix& other) const;
    bool operator!=(const Matrix& other) const;

    // Оператор индексирования (для доступа к строке)
    const std::array<T, Cols>& operator[](size_t index) const;
    std::array<T, Cols>& operator[](size_t index);

    // Дружественные методы ввода/вывода
    friend std::ostream& operator<<<T, Rows, Cols>(std::ostream& os, const Matrix<T, Rows, Cols>& matrix);
    friend std::istream& operator>><T, Rows, Cols>(std::istream& is, Matrix<T, Rows, Cols>& matrix);
};

// --- Реализация методов шаблонного класса Matrix ---

// --- Конструкторы ---

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>::Matrix() {
    fill(T{}); // Инициализация нулями/дефолтным значением типа T
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>::Matrix(const std::array<std::array<T, Cols>, Rows>& inputData)
    : data(inputData) {}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>::Matrix(const Matrix& other)
    : data(other.data) {}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>::Matrix(Matrix&& other) noexcept
    : data(std::move(other.data)) {}

// Конструктор преобразования
template<typename T, size_t Rows, size_t Cols>
template<typename U>
Matrix<T, Rows, Cols>::Matrix(const Matrix<U, Rows, Cols>& other) {
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            data[i][j] = static_cast<T>(other.get(i, j));
        }
    }
}

// --- Методы get/set ---

template<typename T, size_t Rows, size_t Cols>
T Matrix<T, Rows, Cols>::get(size_t i, size_t j) const {
    if (i >= Rows || j >= Cols) {
        throw std::out_of_range("Matrix::get: Index out of bounds.");
    }
    return data[i][j];
}

template<typename T, size_t Rows, size_t Cols>
void Matrix<T, Rows, Cols>::set(size_t i, size_t j, T value) {
    if (i >= Rows || j >= Cols) {
        throw std::out_of_range("Matrix::set: Index out of bounds.");
    }
    data[i][j] = value;
}

// --- Прочие методы ---

template<typename T, size_t Rows, size_t Cols>
void Matrix<T, Rows, Cols>::print() const {
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            std::cout << std::setw(8) << data[i][j] << " ";
        }
        std::cout << "\n";
    }
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols> Matrix<T, Rows, Cols>::transpose() const {
    if (Rows != Cols) {
        throw std::logic_error("Matrix::transpose: Transpose method returning Matrix<T,Rows,Cols> is only valid for square matrices.");
    }

    Matrix<T, Rows, Cols> result; // Для квадратных матриц
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            result.set(j, i, data[i][j]);
        }
    }
    return result;
}

template<typename T, size_t Rows, size_t Cols>
bool Matrix<T, Rows, Cols>::isSquare() const {
    return Rows == Cols;
}

template<typename T, size_t Rows, size_t Cols>
void Matrix<T, Rows, Cols>::fill(T value) {
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            data[i][j] = value;
        }
    }
}

// --- Перегруженные операции ---

// Арифметические (делегирование)
template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols> Matrix<T, Rows, Cols>::operator+(const Matrix& other) const {
    if (Rows != other.rows_static || Cols != other.cols_static) {
        throw std::invalid_argument("Matrix::operator+: Incompatible matrix dimensions for addition.");
    }
    Matrix result;
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }
    return result;
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols> Matrix<T, Rows, Cols>::operator-(const Matrix& other) const {
    if (Rows != other.rows_static || Cols != other.cols_static) {
        throw std::invalid_argument("Matrix::operator-: Incompatible matrix dimensions for subtraction.");
    }
    Matrix result;
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            result.data[i][j] = data[i][j] - other.data[i][j];
        }
    }
    return result;
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols> Matrix<T, Rows, Cols>::operator*(const Matrix& other) const {
    if (Cols != other.rows_static) {
        throw std::invalid_argument("Matrix::operator*: Incompatible matrix dimensions for multiplication (A.cols != B.rows).");
    }
    // Здесь предполагается, что результат A*B (Rows x other.cols_static)
    // должен быть того же размера, что и A (Rows x Cols).
    // Это означает, что other.cols_static должно быть равно Cols.
    if (other.cols_static != Cols) {
        throw std::invalid_argument("Matrix::operator*: Resulting matrix dimensions (A.rows x B.cols) do not match return type (Rows x Cols).");
    }

    Matrix<T, Rows, Cols> result;
    result.fill(T{}); // Инициализация нулями
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            for (size_t k = 0; k < Cols; ++k) { // k пробегает по Cols первой и Rows второй
                result.data[i][j] += data[i][k] * other.data[k][j];
            }
        }
    }
    return result;
}

// Присваивающие арифметические (делегирование)
template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>& Matrix<T, Rows, Cols>::operator+=(const Matrix& other) {
    *this = *this + other; // Делегирование operator+
    return *this;
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>& Matrix<T, Rows, Cols>::operator-=(const Matrix& other) {
    *this = *this - other; // Делегирование operator-
    return *this;
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>& Matrix<T, Rows, Cols>::operator*=(const Matrix& other) {
    *this = *this * other; // Делегирование operator*
    return *this;
}

// Инкремент/Декремент
template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>& Matrix<T, Rows, Cols>::operator++() { // Префиксный
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            ++data[i][j];
        }
    }
    return *this;
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols> Matrix<T, Rows, Cols>::operator++(int) { // Постфиксный
    Matrix temp = *this; // Сохраняем текущее состояние
    ++(*this);           // Вызываем префиксный инкремент
    return temp;         // Возвращаем сохраненное состояние
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>& Matrix<T, Rows, Cols>::operator--() { // Префиксный
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            --data[i][j];
        }
    }
    return *this;
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols> Matrix<T, Rows, Cols>::operator--(int) { // Постфиксный
    Matrix temp = *this; // Сохраняем текущее состояние
    --(*this);           // Вызываем префиксный декремент
    return temp;         // Возвращаем сохраненное состояние
}

// Присваивание
template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>& Matrix<T, Rows, Cols>::operator=(const Matrix& other) {
    if (this != &other) { // Проверка на самоприсваивание
        data = other.data;
    }
    return *this;
}

template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols>& Matrix<T, Rows, Cols>::operator=(Matrix&& other) noexcept {
    if (this != &other) { // Проверка на самоприсваивание
        data = std::move(other.data);
    }
    return *this;
}

// Операторы сравнения
template<typename T, size_t Rows, size_t Cols>
bool Matrix<T, Rows, Cols>::operator==(const Matrix& other) const {
    // Размеры гарантированы шаблоном, сравниваем только содержимое
    return data == other.data;
}

template<typename T, size_t Rows, size_t Cols>
bool Matrix<T, Rows, Cols>::operator!=(const Matrix& other) const {
    return !(*this == other); // Делегирование operator==
}

// Оператор индексирования
template<typename T, size_t Rows, size_t Cols>
const std::array<T, Cols>& Matrix<T, Rows, Cols>::operator[](size_t index) const {
    if (index >= Rows) {
        throw std::out_of_range("Matrix::operator[] const: Row index out of bounds.");
    }
    return data[index];
}

template<typename T, size_t Rows, size_t Cols>
std::array<T, Cols>& Matrix<T, Rows, Cols>::operator[](size_t index) {
    if (index >= Rows) {
        throw std::out_of_range("Matrix::operator[]: Row index out of bounds.");
    }
    return data[index];
}

// --- Дружественные функции ввода/вывода ---

template<typename T, size_t Rows, size_t Cols>
std::ostream& operator<<(std::ostream& os, const Matrix<T, Rows, Cols>& matrix) {
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            os << std::setw(8) << matrix.data[i][j] << " ";
        }
        os << "\n";
    }
    return os;
}

template<typename T, size_t Rows, size_t Cols>
std::istream& operator>>(std::istream& is, Matrix<T, Rows, Cols>& matrix) {
    std::cout << "Type " << Rows << "x" << Cols << " matrix elements\n";
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            T value;
            is >> value;
            if (is.fail()) {
                is.clear();
                is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                throw std::runtime_error("Invalid input for matrix element.");
            }
            matrix.data[i][j] = value;
        }
    }
    return is;
}

#endif