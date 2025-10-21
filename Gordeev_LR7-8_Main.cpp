#include "Gordeev_LR7-8_Matrix.h" // <--- ИЗМЕНЕНО ТУТ
#include "Gordeev_LR7-8_Methods.h" // Включаем все вспомогательные функции и демонстрации

#include <iostream>
#include <map>
#include <functional>
#include <vector>
#include <limits> // Для numeric_limits
#include <iomanip> // Для setw

// --- Глобальные (или статические в main) объекты для демонстраций ---
// Используем статические переменные в main, чтобы они сохраняли состояние между вызовами меню.
// Или передаем их в лямбды по ссылке.
// Для простоты и гибкости, давайте определим их здесь и передадим в лямбды по ссылке.

// Пример матриц для демонстраций
static Matrix<int, 2, 2> matrix_int_2x2_A;
static Matrix<int, 2, 2> matrix_int_2x2_B;
static Matrix<double, 3, 3> matrix_double_3x3_square;
static Matrix<float, 4, 1> matrix_float_4x1_vector_A;
static Matrix<float, 4, 1> matrix_float_4x1_vector_B;

// Коллекция матриц для демонстрации sumMatrices
static std::vector<Matrix<int, 2, 2>> matrix_int_2x2_collection;

// --- Функции для меню ---

void printMainMenu() {
    std::cout << "\n--- ГЛАВНОЕ МЕНЮ ДЕМОНСТРАЦИИ КЛАССА MATRIX ---\n";
    std::cout << "1.  Ввести значения для Matrix<int, 2, 2> A\n";
    std::cout << "2.  Ввести значения для Matrix<int, 2, 2> B\n";
    std::cout << "3.  Ввести значения для Matrix<double, 3, 3> (квадратная)\n";
    std::cout << "4.  Ввести значения для Matrix<float, 4, 1> Vector A\n";
    std::cout << "5.  Ввести значения для Matrix<float, 4, 1> Vector B\n";
    std::cout << "------------------------------------------------\n";
    std::cout << "6.  Демонстрация конструкторов и базовых методов (get/set, transpose, fill, isSquare)\n";
    std::cout << "7.  Демонстрация арифметических операций (+, -, *, +=, -=, *=)\n";
    std::cout << "8.  Демонстрация инкремента/декремента (++, --)\n";
    std::cout << "9.  Демонстрация операций присваивания (=, =&&)\n";
    std::cout << "10. Демонстрация операций сравнения (==, !=)\n";
    std::cout << "11. Демонстрация оператора индексирования ([] (строка))\n";
    std::cout << "12. Демонстрация потокового ввода/вывода (<<, >>)\n";
    std::cout << "------------------------------------------------\n";
    std::cout << "13. Демонстрация методов квадратной матрицы (Determinant, Inverse, Trace)\n";
    std::cout << "14. Демонстрация методов векторов (Norm, Dot Product)\n";
    std::cout << "------------------------------------------------\n";
    std::cout << "15. Демонстрация MatrixAdapter (конвертация в std::vector, std::deque, std::set, анализ, подсчет уникальных)\n";
    std::cout << "16. Демонстрация операций с коллекцией матриц (SumMatrices)\n";
    std::cout << "------------------------------------------------\n";
    std::cout << "0.  Выход\n";
    std::cout << "------------------------------------------------\n";
    std::cout << "Выберите действие: ";
}

int main() {
    // Инициализация матриц значениями по умолчанию или для удобства
    matrix_int_2x2_A.set(0,0,1); matrix_int_2x2_A.set(0,1,2);
    matrix_int_2x2_A.set(1,0,3); matrix_int_2x2_A.set(1,1,4);

    matrix_int_2x2_B.set(0,0,5); matrix_int_2x2_B.set(0,1,6);
    matrix_int_2x2_B.set(1,0,7); matrix_int_2x2_B.set(1,1,8);

    matrix_double_3x3_square.set(0,0,1.0); matrix_double_3x3_square.set(0,1,2.0); matrix_double_3x3_square.set(0,2,3.0);
    matrix_double_3x3_square.set(1,0,0.0); matrix_double_3x3_square.set(1,1,1.0); matrix_double_3x3_square.set(1,2,4.0);
    matrix_double_3x3_square.set(2,0,5.0); matrix_double_3x3_square.set(2,1,6.0); matrix_double_3x3_square.set(2,2,0.0);

    matrix_float_4x1_vector_A.set(0,0,1.1f); matrix_float_4x1_vector_A.set(1,0,2.2f);
    matrix_float_4x1_vector_A.set(2,0,3.3f); matrix_float_4x1_vector_A.set(3,0,4.4f);

    matrix_float_4x1_vector_B.set(0,0,5.5f); matrix_float_4x1_vector_B.set(1,0,6.6f);
    matrix_float_4x1_vector_B.set(2,0,7.7f); matrix_float_4x1_vector_B.set(3,0,8.8f);

    // Заполнение коллекции для demoCollectionOperations
    matrix_int_2x2_collection.push_back(matrix_int_2x2_A);
    matrix_int_2x2_collection.push_back(matrix_int_2x2_B);
    matrix_int_2x2_collection.push_back(matrix_int_2x2_A + matrix_int_2x2_B);

    std::map<int, std::function<void()>> menu_actions;

    // --- Пункты меню для ввода данных ---
    menu_actions[1] = [&]() {
        try { inputMatrix(matrix_int_2x2_A, "Введите элементы для Matrix<int, 2, 2> A:"); }
        catch (const std::exception& e) { std::cerr << "Input error: " << e.what() << "\n"; }
    };
    menu_actions[2] = [&]() {
        try { inputMatrix(matrix_int_2x2_B, "Введите элементы для Matrix<int, 2, 2> B:"); }
        catch (const std::exception& e) { std::cerr << "Input error: " << e.what() << "\n"; }
    };
    menu_actions[3] = [&]() {
        try { inputMatrix(matrix_double_3x3_square, "Введите элементы для Matrix<double, 3, 3> (квадратная):"); }
        catch (const std::exception& e) { std::cerr << "Input error: " << e.what() << "\n"; }
    };
    menu_actions[4] = [&]() {
        try { inputMatrix(matrix_float_4x1_vector_A, "Введите элементы для Matrix<float, 4, 1> Vector A:"); }
        catch (const std::exception& e) { std::cerr << "Input error: " << e.what() << "\n"; }
    };
    menu_actions[5] = [&]() {
        try { inputMatrix(matrix_float_4x1_vector_B, "Введите элементы для Matrix<float, 4, 1> Vector B:"); }
        catch (const std::exception& e) { std::cerr << "Input error: " << e.what() << "\n"; }
    };

    // --- Пункты меню для демонстрации функциональности ---
    menu_actions[6] = [&]() {
        Matrix<int, 2, 2> temp_copy_target; // Временная матрица для демонстрации set/fill
        demoConstructorsAndBasicOps(matrix_int_2x2_A, temp_copy_target);
    };
    menu_actions[7] = [&]() { demoArithmeticOps(matrix_int_2x2_A, matrix_int_2x2_B); };
    menu_actions[8] = [&]() { demoIncDecOps(matrix_int_2x2_A); };
    menu_actions[9] = [&]() {
        Matrix<int, 2, 2> dest_matrix; // Для демонстрации присваивания
        demoAssignmentOps(matrix_int_2x2_A, dest_matrix);
    };
    menu_actions[10] = [&]() { demoComparisonOps(matrix_int_2x2_A, matrix_int_2x2_B); };
    menu_actions[11] = [&]() { demoIndexingOp(matrix_int_2x2_A); };
    menu_actions[12] = [&]() { demoStreamIO(matrix_int_2x2_A); }; // Обновит matrix_int_2x2_A

    // --- Специализации ---
    menu_actions[13] = [&]() { demoSquareMatrixMethods(matrix_double_3x3_square); };
    menu_actions[14] = [&]() { demoVectorMethods(matrix_float_4x1_vector_A, matrix_float_4x1_vector_B); };

    // --- Адаптер и коллекции ---
    menu_actions[15] = [&]() { demoMatrixAdapter(matrix_int_2x2_A); };
    menu_actions[16] = [&]() { demoCollectionOperations(matrix_int_2x2_collection); };

    int choice;
    do {
        printMainMenu();
        choice = inputValue<int>(); // Используем шаблонную функцию ввода
        std::cout << "\n";

        if (choice == 0) {
            std::cout << "Выход из программы.\n";
            break;
        }

        auto it = menu_actions.find(choice);
        if (it != menu_actions.end()) {
            try {
                it->second(); // Выполняем выбранное действие
            } catch (const std::exception& e) {
                std::cerr << "Ошибка выполнения действия: " << e.what() << "\n";
            }
        } else {
            std::cout << "Некорректный выбор. Пожалуйста, попробуйте снова.\n";
        }
        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get(); // Ждем нажатия Enter
    } while (true);

    return 0;
}