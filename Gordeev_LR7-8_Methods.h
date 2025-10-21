#ifndef GORDEEV_LR7_8_METHODS_H
#define GORDEEV_LR7_8_METHODS_H

#include "Gordeev_LR7-8_Matrix.h" // <--- ИЗМЕНЕНО ТУТ

// ... (остальной код Gordeev_LR7-8_Methods.h остается без изменений) ...

#include <iostream>
#include <string>
#include <limits>
#include <sstream>
#include <vector>
#include <deque>
#include <set>
#include <map>
#include <cmath>
#include <type_traits>
#include <stdexcept>
#include <algorithm>
#include <functional>
#include <iomanip> // Для форматирования вывода

// ---------------------------
// Проверка корректности ввода
// ---------------------------

template<typename T>
bool checkInputStream(std::istream& is, T& out) {
    if (!(is >> out)) {
        return false;
    }
    return true;
}

inline bool checkInputStream(std::istream& is, std::string& out) {
    std::string tmp;
    if (!std::getline(is >> std::ws, tmp)) return false;
    out = tmp;
    return true;
}

// ---------------------------
// Ввод числовых и текстовых значений
// ---------------------------

template<typename T>
T inputValue(const std::string& prompt = "") {
    static_assert(std::is_arithmetic<T>::value, "inputValue<T> requires arithmetic type T");
    T value;
    while (true) {
        if (!prompt.empty()) std::cout << prompt;
        if (checkInputStream(std::cin, value)) {
            return value;
        } else {
            std::cout << "Неверный ввод. Попробуйте снова.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

inline std::string inputValue(const std::string& prompt = "") {
    std::string value;
    while (true) {
        if (!prompt.empty()) std::cout << prompt;
        if (checkInputStream(std::cin, value)) {
            return value;
        } else {
            std::cout << "Неверный ввод строки. Попробуйте снова.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

// ---------------------------
// Ввод матрицы общего размера
// ---------------------------

template<typename T, size_t Rows, size_t Cols>
void inputMatrix(Matrix<T, Rows, Cols>& m, const std::string& prompt = "") {
    if (!prompt.empty()) std::cout << prompt << "\n";
    for (size_t i = 0; i < Rows; ++i) {
        for (size_t j = 0; j < Cols; ++j) {
            std::ostringstream os;
            os << "m[" << i << "][" << j << "] = ";
            T val = inputValue<T>(os.str());
            m.set(i, j, val);
        }
    }
}

// ---------------------------
// Отображение матрицы и коллекций
// ---------------------------

template<typename T, size_t Rows, size_t Cols>
void displayMatrix(const Matrix<T, Rows, Cols>& m, std::ostream& os = std::cout) {
    os << m; // Используем перегруженный оператор <<
}

template<typename T, size_t Rows, size_t Cols>
void displayMatrixCollection(const std::vector<Matrix<T, Rows, Cols>>& vec, std::ostream& os = std::cout) {
    if (vec.empty()) {
        os << "Коллекция матриц пуста.\n";
        return;
    }
    for (size_t k = 0; k < vec.size(); ++k) {
        os << "Matrix " << k << ":\n";
        displayMatrix<T, Rows, Cols>(vec[k], os);
        os << "\n";
    }
}

// ---------------------------
// Демонстрационные функции конструкторов и операций
// ---------------------------

template<typename T, size_t Rows, size_t Cols>
void demoConstructorsAndBasicOps(Matrix<T, Rows, Cols>& m_param, Matrix<T, Rows, Cols>& m_copy_target) {
    std::cout << "\n--- Демонстрация конструкторов и базовых операций ---\n";

    // 1. Конструктор по умолчанию
    Matrix<T, Rows, Cols> m_default;
    std::cout << "1. Default matrix (" << Rows << "x" << Cols << ", type " << typeid(T).name() << "):\n";
    displayMatrix(m_default);

    // 2. Параметризованный конструктор (используем m_param, которую заполнили извне)
    std::cout << "2. Parametrized matrix (m_param):\n";
    displayMatrix(m_param);

    // 3. Конструктор копирования
    Matrix<T, Rows, Cols> m_copy_from_param(m_param);
    std::cout << "3. Copy matrix (from m_param):\n";
    displayMatrix(m_copy_from_param);

    // 4. Конструктор перемещения
    Matrix<T, Rows, Cols> m_move(std::move(m_copy_from_param));
    std::cout << "4. Moved matrix (from m_copy_from_param, now m_copy_from_param is in valid but unspecified state):\n";
    displayMatrix(m_move);

    // 5. Конструктор преобразования (из Matrix<U, R, C> в Matrix<T, R, C>)
    if constexpr (!std::is_same<T, double>::value) { // Если T не double, можем преобразовать из double
        std::cout << "5. Conversion constructor (from double to current type):\n";
        Matrix<double, Rows, Cols> m_double;
        m_double.fill(1.5);
        Matrix<T, Rows, Cols> m_from_double = Matrix<T, Rows, Cols>(m_double); // Явный вызов конструктора преобразования
        std::cout << "Matrix<double, R, C> filled with 1.5:\n";
        displayMatrix(m_double);
        std::cout << "Converted Matrix<T, R, C>:\n";
        displayMatrix(m_from_double);
    } else { // Если T уже double, преобразуем из int
        std::cout << "5. Conversion constructor (from int to current type):\n";
        Matrix<int, Rows, Cols> m_int;
        m_int.fill(5);
        Matrix<T, Rows, Cols> m_from_int = Matrix<T, Rows, Cols>(m_int);
        std::cout << "Matrix<int, R, C> filled with 5:\n";
        displayMatrix(m_int);
        std::cout << "Converted Matrix<T, R, C>:\n";
        displayMatrix(m_from_int);
    }


    // Методы get/set
    std::cout << "\n--- Методы get/set ---\n";
    try {
        std::cout << "m_param.get(0,0) = " << m_param.get(0, 0) << "\n";
        m_copy_target.set(0, 0, static_cast<T>(999));
        std::cout << "m_copy_target after set(0,0,999):\n";
        displayMatrix(m_copy_target);
    } catch (const std::exception& e) {
        std::cerr << "Error in get/set: " << e.what() << "\n";
    }

    // transpose
    std::cout << "\n--- Метод transpose() ---\n";
    try {
        if (m_param.isSquare()) {
            auto trans = m_param.transpose();
            std::cout << "Transpose of m_param:\n";
            displayMatrix(trans);
        } else {
            std::cout << "Matrix is not square, transpose() method (returning same size) is not applicable.\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error in transpose: " << e.what() << "\n";
    }

    // isSquare & fill
    std::cout << "\n--- Методы isSquare() и fill() ---\n";
    std::cout << "m_param.isSquare(): " << (m_param.isSquare() ? "true" : "false") << "\n";
    m_copy_target.fill(static_cast<T>(7));
    std::cout << "m_copy_target after fill(7):\n";
    displayMatrix(m_copy_target);

    std::cout << "--- Конец демонстрации конструкторов и базовых операций ---\n\n";
}

template<typename T, size_t Rows, size_t Cols>
void demoArithmeticOps(Matrix<T, Rows, Cols>& m1, Matrix<T, Rows, Cols>& m2) {
    std::cout << "\n--- Демонстрация арифметических операций ---\n";
    std::cout << "Matrix A:\n"; displayMatrix(m1);
    std::cout << "Matrix B:\n"; displayMatrix(m2);

    try {
        // +
        auto sum = m1 + m2;
        std::cout << "A + B:\n"; displayMatrix(sum);

        // -
        auto diff = m1 - m2;
        std::cout << "A - B:\n"; displayMatrix(diff);

        // * (матричное умножение)
        if constexpr (Cols == Rows) { // Для матричного умножения A*B, A.cols должно быть равно B.rows
                                      // и результат должен быть A.rows x B.cols.
                                      // Наш operator* возвращает Matrix<T, Rows, Cols>,
                                      // что означает, что обе матрицы должны быть квадратными и одного размера.
            auto prod = m1 * m2;
            std::cout << "A * B (matrix multiplication):\n"; displayMatrix(prod);
        } else {
            std::cout << "Matrix multiplication A*B is not applicable for non-square matrices of type Matrix<T,R,C>.\n";
        }

        // +=
        Matrix<T, Rows, Cols> m1_copy_add = m1;
        m1_copy_add += m2;
        std::cout << "A += B:\n"; displayMatrix(m1_copy_add);

        // -=
        Matrix<T, Rows, Cols> m1_copy_sub = m1;
        m1_copy_sub -= m2;
        std::cout << "A -= B:\n"; displayMatrix(m1_copy_sub);

        // *=
        if constexpr (Cols == Rows) {
            Matrix<T, Rows, Cols> m1_copy_mul = m1;
            m1_copy_mul *= m2;
            std::cout << "A *= B:\n"; displayMatrix(m1_copy_mul);
        }

    } catch (const std::exception& e) {
        std::cerr << "Error during arithmetic operations: " << e.what() << "\n";
    }
    std::cout << "--- Конец демонстрации арифметических операций ---\n\n";
}

template<typename T, size_t Rows, size_t Cols>
void demoIncDecOps(Matrix<T, Rows, Cols>& m) {
    std::cout << "\n--- Демонстрация инкремента/декремента ---\n";
    std::cout << "Original matrix:\n"; displayMatrix(m);

    Matrix<T, Rows, Cols> m_test = m;

    // Префиксный инкремент
    ++m_test;
    std::cout << "After prefix ++ (m_test):\n"; displayMatrix(m_test);

    // Постфиксный инкремент
    Matrix<T, Rows, Cols> m_post_inc_res = m_test++;
    std::cout << "After postfix ++ (result of operation):\n"; displayMatrix(m_post_inc_res);
    std::cout << "After postfix ++ (m_test itself):\n"; displayMatrix(m_test);

    // Префиксный декремент
    --m_test;
    std::cout << "After prefix -- (m_test):\n"; displayMatrix(m_test);

    // Постфиксный декремент
    Matrix<T, Rows, Cols> m_post_dec_res = m_test--;
    std::cout << "After postfix -- (result of operation):\n"; displayMatrix(m_post_dec_res);
    std::cout << "After postfix -- (m_test itself):\n"; displayMatrix(m_test);

    std::cout << "--- Конец демонстрации инкремента/декремента ---\n\n";
}

template<typename T, size_t Rows, size_t Cols>
void demoAssignmentOps(Matrix<T, Rows, Cols>& m_source, Matrix<T, Rows, Cols>& m_dest) {
    std::cout << "\n--- Демонстрация операций присваивания ---\n";
    std::cout << "Source matrix:\n"; displayMatrix(m_source);
    std::cout << "Destination matrix (before assignment):\n"; displayMatrix(m_dest);

    // Присваивание копированием
    m_dest = m_source;
    std::cout << "Destination matrix after copy assignment (=):\n"; displayMatrix(m_dest);

    // Присваивание перемещением
    Matrix<T, Rows, Cols> m_temp_move = m_source; // Создаем временную копию для перемещения
    Matrix<T, Rows, Cols> m_move_dest;
    m_move_dest = std::move(m_temp_move);
    std::cout << "Destination matrix after move assignment (=&&):\n"; displayMatrix(m_move_dest);
    std::cout << "Source matrix after move (m_temp_move is now in unspecified state):\n"; displayMatrix(m_temp_move); // Будет нулями, если конструктор по умолчанию так делает

    std::cout << "--- Конец демонстрации операций присваивания ---\n\n";
}

template<typename T, size_t Rows, size_t Cols>
void demoComparisonOps(const Matrix<T, Rows, Cols>& m1, const Matrix<T, Rows, Cols>& m2) {
    std::cout << "\n--- Демонстрация операций сравнения ---\n";
    std::cout << "Matrix A:\n"; displayMatrix(m1);
    std::cout << "Matrix B:\n"; displayMatrix(m2);

    std::cout << "A == B: " << (m1 == m2 ? "true" : "false") << "\n";
    std::cout << "A != B: " << (m1 != m2 ? "true" : "false") << "\n";

    Matrix<T, Rows, Cols> m_equal = m1;
    std::cout << "Matrix C (copy of A):\n"; displayMatrix(m_equal);
    std::cout << "A == C: " << (m1 == m_equal ? "true" : "false") << "\n";
    std::cout << "A != C: " << (m1 != m_equal ? "true" : "false") << "\n";

    std::cout << "--- Конец демонстрации операций сравнения ---\n\n";
}

template<typename T, size_t Rows, size_t Cols>
void demoIndexingOp(Matrix<T, Rows, Cols>& m) {
    std::cout << "\n--- Демонстрация оператора индексирования [] ---\n";
    std::cout << "Matrix:\n"; displayMatrix(m);

    try {
        std::cout << "Element m[0][0] = " << m[0][0] << "\n";
        std::cout << "Changing m[0][0] to 100...\n";
        m[0][0] = static_cast<T>(100);
        std::cout << "New m[0][0] = " << m[0][0] << "\n";
        std::cout << "Matrix after change:\n"; displayMatrix(m);

        // Попытка доступа к несуществующему индексу
        // std::cout << m[Rows][0] << "\n"; // Это вызовет исключение
    } catch (const std::exception& e) {
        std::cerr << "Error in indexing operator: " << e.what() << "\n";
    }
    std::cout << "--- Конец демонстрации оператора индексирования ---\n\n";
}

template<typename T, size_t Rows, size_t Cols>
void demoStreamIO(Matrix<T, Rows, Cols>& m) {
    std::cout << "\n--- Демонстрация потокового ввода/вывода (<<, >>) ---\n";
    std::cout << "Current matrix:\n"; displayMatrix(m);

    // Вывод через <<
    std::cout << "Matrix via operator<<:\n" << m;

    // Ввод через >>
    try {
        Matrix<T, Rows, Cols> m_input;
        std::cin >> m_input; // Оператор >> сам выведет подсказку
        std::cout << "Matrix read via operator>>:\n";
        displayMatrix(m_input);
        m = m_input; // Обновим исходную матрицу для дальнейших демонстраций
    } catch (const std::exception& e) {
        std::cerr << "Error during stream input: " << e.what() << "\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cout << "--- Конец демонстрации потокового ввода/вывода ---\n\n";
}

// ---------------------------
// Специализации шаблона: квадратные матрицы
// ---------------------------

// Вспомогательная функция для получения минорной матрицы
template<typename T, size_t N>
Matrix<T, N - 1, N - 1> minorMatrix(const Matrix<T, N, N>& m, size_t removeRow, size_t removeCol) {
    Matrix<T, N - 1, N - 1> result;
    size_t r = 0;
    for (size_t i = 0; i < N; ++i) {
        if (i == removeRow) continue;
        size_t c = 0;
        for (size_t j = 0; j < N; ++j) {
            if (j == removeCol) continue;
            result.set(r, c, m.get(i, j));
            ++c;
        }
        ++r;
    }
    return result;
}

// Рекурсивное вычисление детерминанта
template<typename T, size_t N>
T determinant(const Matrix<T, N, N>& m) {
    static_assert(N >= 1, "Determinant requires N>=1");
    if constexpr (N == 1) {
        return m.get(0, 0);
    } else if constexpr (N == 2) {
        return m.get(0, 0) * m.get(1, 1) - m.get(0, 1) * m.get(1, 0);
    } else {
        T det = T();
        for (size_t col = 0; col < N; ++col) {
            T cofactor_val = m.get(0, col);
            Matrix<T, N - 1, N - 1> minor = minorMatrix<T, N>(m, 0, col);
            T minorDet = determinant<T, N - 1>(minor);
            if (col % 2 == 0)
                det += cofactor_val * minorDet;
            else
                det -= cofactor_val * minorDet;
        }
        return det;
    }
}

// Обращение матрицы методом Гаусса-Жордана
template<typename T, size_t N>
Matrix<T, N, N> inverseMatrix(const Matrix<T, N, N>& m) {
    static_assert(N >= 1, "Inverse requires N>=1");
    T det = determinant<T, N>(m);
    // Для типов T, которые могут быть int, float, double
    if (std::abs(static_cast<double>(det)) < std::numeric_limits<double>::epsilon()) {
        throw std::runtime_error("Matrix is singular (determinant == 0), cannot invert.");
    }

    Matrix<T, N, N> lhs = m;
    Matrix<T, N, N> rhs; // identity matrix
    rhs.fill(T{});
    for (size_t i = 0; i < N; ++i) rhs.set(i, i, static_cast<T>(1));

    for (size_t col = 0; col < N; ++col) {
        size_t pivot_row = col;
        for (size_t i = col + 1; i < N; ++i) {
            if (std::abs(static_cast<double>(lhs.get(i, col))) > std::abs(static_cast<double>(lhs.get(pivot_row, col)))) {
                pivot_row = i;
            }
        }

        if (pivot_row != col) {
            for (size_t j = 0; j < N; ++j) {
                T temp_lhs = lhs.get(col, j);
                lhs.set(col, j, lhs.get(pivot_row, j));
                lhs.set(pivot_row, j, temp_lhs);

                T temp_rhs = rhs.get(col, j);
                rhs.set(col, j, rhs.get(pivot_row, j));
                rhs.set(pivot_row, j, temp_rhs);
            }
        }

        T divisor = lhs.get(col, col);
        if (std::abs(static_cast<double>(divisor)) < std::numeric_limits<double>::epsilon()) {
            throw std::runtime_error("Matrix is singular during elimination (zero pivot).");
        }

        for (size_t j = 0; j < N; ++j) {
            lhs.set(col, j, lhs.get(col, j) / divisor);
            rhs.set(col, j, rhs.get(col, j) / divisor);
        }

        for (size_t i = 0; i < N; ++i) {
            if (i != col) {
                T factor = lhs.get(i, col);
                for (size_t j = 0; j < N; ++j) {
                    lhs.set(i, j, lhs.get(i, j) - factor * lhs.get(col, j));
                    rhs.set(i, j, rhs.get(i, j) - factor * rhs.get(col, j));
                }
            }
        }
    }
    return rhs;
}

// Демонстрация для квадратных матриц
template<typename T, size_t N>
void demoSquareMatrixMethods(Matrix<T, N, N>& m) {
    static_assert(N >= 1, "demoSquareMatrixMethods requires N >= 1");
    std::cout << "\n--- Демонстрация методов квадратной матрицы (" << N << "x" << N << ", type " << typeid(T).name() << ") ---\n";
    std::cout << "Original matrix:\n"; displayMatrix(m);
    try {
        T det = determinant<T, N>(m);
        std::cout << "Determinant = " << det << "\n";

        Matrix<T, N, N> inv = inverseMatrix<T, N>(m);
        std::cout << "Inverse matrix:\n";
        displayMatrix(inv);

        // Проверка: M * M_inv = I
        Matrix<T, N, N> identity_check = m * inv;
        std::cout << "M * M_inv (should be Identity):\n";
        displayMatrix(identity_check);

    } catch (const std::exception& e) {
        std::cerr << "Error (square matrix methods): " << e.what() << "\n";
    }
    std::cout << "--- Конец демонстрации квадратной матрицы ---\n\n";
}

// ---------------------------
// Специализации шаблона: векторы (Cols == 1)
// ---------------------------

template<typename T, size_t Rows>
T vectorNorm(const Matrix<T, Rows, 1>& v) {
    if constexpr (Rows == 0) {
        throw std::runtime_error("Vector has zero length.");
    }
    long double sum_sq = 0;
    for (size_t i = 0; i < Rows; ++i) {
        long double val = static_cast<long double>(v.get(i, 0));
        sum_sq += val * val;
    }
    return static_cast<T>(std::sqrt(sum_sq));
}

template<typename T, size_t Rows>
T dotProduct(const Matrix<T, Rows, 1>& a, const Matrix<T, Rows, 1>& b) {
    if constexpr (Rows == 0) {
        throw std::runtime_error("Vectors have zero length.");
    }
    long double sum = 0;
    for (size_t i = 0; i < Rows; ++i) {
        sum += static_cast<long double>(a.get(i, 0)) * static_cast<long double>(b.get(i, 0));
    }
    return static_cast<T>(sum);
}

template<typename T, size_t Rows>
void demoVectorMethods(Matrix<T, Rows, 1>& v1, Matrix<T, Rows, 1>& v2) {
    std::cout << "\n--- Демонстрация векторных методов (" << Rows << "x1, type " << typeid(T).name() << ") ---\n";
    std::cout << "Vector 1:\n"; displayMatrix<T, Rows, 1>(v1);
    std::cout << "Vector 2:\n"; displayMatrix<T, Rows, 1>(v2);
    try {
        auto n1 = vectorNorm(v1);
        auto n2 = vectorNorm(v2);
        std::cout << "Norm(Vector 1) = " << n1 << "\n";
        std::cout << "Norm(Vector 2) = " << n2 << "\n";

        auto dp = dotProduct(v1, v2);
        std::cout << "Dot product (Vector 1 * Vector 2) = " << dp << "\n";

    } catch (const std::exception& e) {
        std::cerr << "Error (vector methods): " << e.what() << "\n";
    }
    std::cout << "--- Конец демонстрации векторных методов ---\n\n";
}

// ---------------------------
// Шаблонный класс-адаптер MatrixAdapter<Container>
// ---------------------------

template<template <typename, typename...> class Container, typename T, size_t Rows, size_t Cols>
class MatrixAdapter {
public:
    using value_type = T;
    using container_type = Container<T>;

    // Преобразование матрицы в контейнер в построчном порядке
    static container_type toContainer(const Matrix<T, Rows, Cols>& m) {
        container_type out;
        for (size_t i = 0; i < Rows; ++i) {
            for (size_t j = 0; j < Cols; ++j) {
                if constexpr (std::is_same_v<container_type, std::vector<T>> || std::is_same_v<container_type, std::deque<T>>) {
                    out.push_back(m.get(i, j));
                } else {
                    throw std::logic_error("MatrixAdapter::toContainer: Unsupported container type for generic conversion.");
                }
            }
        }
        return out;
    }

    // Анализ: частота встречаемости элементов (в std::map)
    static std::map<T, size_t> analyze(const Matrix<T, Rows, Cols>& m) {
        std::map<T, size_t> freq;
        for (size_t i = 0; i < Rows; ++i)
            for (size_t j = 0; j < Cols; ++j)
                ++freq[m.get(i, j)];
        return freq;
    }

    // Подсчёт уникальных элементов
    static size_t countUnique(const Matrix<T, Rows, Cols>& m) {
        std::set<T> s;
        for (size_t i = 0; i < Rows; ++i)
            for (size_t j = 0; j < Cols; ++j)
                s.insert(m.get(i, j));
        return s.size();
    }
};

// Специализация MatrixAdapter для std::set
template<typename T, size_t Rows, size_t Cols>
class MatrixAdapter<std::set, T, Rows, Cols> {
public:
    using value_type = T;
    using container_type = std::set<T>;

    static container_type toContainer(const Matrix<T, Rows, Cols>& m) {
        container_type out;
        for (size_t i = 0; i < Rows; ++i)
            for (size_t j = 0; j < Cols; ++j)
                out.insert(m.get(i, j));
        return out;
    }

    // Метод, который проверяет уникальность элементов при преобразовании в set
    static container_type toSetWithUniqueCheck(const Matrix<T, Rows, Cols>& m) {
        std::set<T> s;
        for (size_t i = 0; i < Rows; ++i) {
            for (size_t j = 0; j < Cols; ++j) {
                T val = m.get(i, j);
                if (s.count(val) > 0) { // Если элемент уже есть
                    throw std::invalid_argument("Matrix contains duplicate elements, cannot convert to set with unique check.");
                }
                s.insert(val);
            }
        }
        return s;
    }

    static std::map<T, size_t> analyze(const Matrix<T, Rows, Cols>& m) {
        std::map<T, size_t> freq;
        for (size_t i = 0; i < Rows; ++i)
            for (size_t j = 0; j < Cols; ++j)
                ++freq[m.get(i, j)];
        return freq;
    }

    static size_t countUnique(const Matrix<T, Rows, Cols>& m) {
        return MatrixAdapter<std::vector, T, Rows, Cols>::countUnique(m); // Делегируем к общей реализации
    }
};

template<typename T, size_t Rows, size_t Cols>
void demoMatrixAdapter(const Matrix<T, Rows, Cols>& m) {
    std::cout << "\n--- Демонстрация MatrixAdapter (" << Rows << "x" << Cols << ", type " << typeid(T).name() << ") ---\n";
    std::cout << "Original matrix:\n"; displayMatrix(m);

    try {
        // Конвертация в std::vector
        std::vector<T> vec = MatrixAdapter<std::vector, T, Rows, Cols>::toContainer(m);
        std::cout << "Converted to std::vector: [";
        for (const auto& val : vec) std::cout << val << " ";
        std::cout << "]\n";

        // Конвертация в std::deque
        std::deque<T> deq = MatrixAdapter<std::deque, T, Rows, Cols>::toContainer(m);
        std::cout << "Converted to std::deque: [";
        for (const auto& val : deq) std::cout << val << " ";
        std::cout << "]\n";

        // Конвертация в std::set (без проверки на дубликаты)
        std::set<T> set_data = MatrixAdapter<std::set, T, Rows, Cols>::toContainer(m);
        std::cout << "Converted to std::set: {";
        for (const auto& val : set_data) std::cout << val << " ";
        std::cout << "}\n";

        // Анализ элементов
        std::map<T, size_t> freq = MatrixAdapter<std::vector, T, Rows, Cols>::analyze(m);
        std::cout << "Element frequencies:\n";
        for (const auto& pair : freq) {
            std::cout << "  " << pair.first << ": " << pair.second << " times\n";
        }

        // Подсчет уникальных элементов
        size_t unique_count = MatrixAdapter<std::vector, T, Rows, Cols>::countUnique(m);
        std::cout << "Number of unique elements: " << unique_count << "\n";

        // Конвертация в std::set с проверкой на дубликаты
        // Создадим матрицу с дубликатами для теста
        Matrix<T, Rows, Cols> m_with_duplicates = m;
        if (Rows > 0 && Cols > 1) {
            m_with_duplicates.set(0, 1, m_with_duplicates.get(0, 0)); // Создаем дубликат
            std::cout << "\nMatrix with duplicates for set conversion test:\n";
            displayMatrix(m_with_duplicates);
            try {
                std::set<T> set_checked = MatrixAdapter<std::set, T, Rows, Cols>::toSetWithUniqueCheck(m_with_duplicates);
                std::cout << "Converted to std::set (with unique check): {";
                for (const auto& val : set_checked) std::cout << val << " ";
                std::cout << "}\n";
            } catch (const std::invalid_argument& e) {
                std::cerr << "Error converting to std::set with unique check: " << e.what() << "\n";
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "Error in MatrixAdapter demo: " << e.what() << "\n";
    }
    std::cout << "--- Конец демонстрации MatrixAdapter ---\n\n";
}

// ---------------------------
// Прочие вспомогательные функции
// ---------------------------

// Вычисление следа матрицы (только для квадратной)
template<typename T, size_t Rows, size_t Cols>
T traceMatrix(const Matrix<T, Rows, Cols>& m) {
    if (Rows != Cols) throw std::invalid_argument("Trace is defined only for square matrices.");
    T sum = T();
    for (size_t i = 0; i < Rows; ++i) sum += m.get(i, i);
    return sum;
}

// Сумма всех матриц в массиве (vector).
template<typename T, size_t Rows, size_t Cols>
Matrix<T, Rows, Cols> sumMatrices(const std::vector<Matrix<T, Rows, Cols>>& arr) {
    if (arr.empty()) throw std::invalid_argument("Array of matrices is empty, cannot sum.");
    Matrix<T, Rows, Cols> result;
    result.fill(T{}); // Инициализация нулевой матрицей
    for (const auto& m : arr) {
        result = result + m; // Используем перегруженный operator+
    }
    return result;
}

template<typename T, size_t Rows, size_t Cols>
void demoCollectionOperations(const std::vector<Matrix<T, Rows, Cols>>& matrices) {
    std::cout << "\n--- Демонстрация операций с коллекциями матриц (" << Rows << "x" << Cols << ", type " << typeid(T).name() << ") ---\n";
    std::cout << "Matrices in collection:\n";
    displayMatrixCollection(matrices);

    try {
        // Сумма всех матриц
        Matrix<T, Rows, Cols> sum = sumMatrices(matrices);
        std::cout << "Sum of all matrices in collection:\n";
        displayMatrix(sum);

        // След матрицы (если квадратная)
        if constexpr (Rows == Cols) {
            std::cout << "\nTraces of individual matrices:\n";
            for (size_t i = 0; i < matrices.size(); ++i) {
                T tr = traceMatrix(matrices[i]);
                std::cout << "  Trace of Matrix " << i << " = " << tr << "\n";
            }
        } else {
            std::cout << "Trace is only defined for square matrices.\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Error in collection operations: " << e.what() << "\n";
    }
    std::cout << "--- Конец демонстрации операций с коллекциями матриц ---\n\n";
}


#endif