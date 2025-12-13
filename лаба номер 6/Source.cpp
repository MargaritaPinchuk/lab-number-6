#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <typeinfo>
#include <iomanip>

using std::cout;
using std::cin;
using std::setw;
using std::setprecision;
using std::fixed;


// для ввода массива с клавиатуры
template <typename T>
void inputArray(T*& arr, int32_t& size) {
    cout << "Введите размер массива: ";
    cin >> size;

    if (size <= 0) {
        throw "Ошибка: размер массива должен быть больше 0!";
    }

    arr = new T[size];

    cout << "Введите " << size << " элементов:\n";
    for (size_t i = 0; i < size; ++i) {
        cout << "Элемент " << (i + 1) << ':';
        cin >> arr[i];   
    }
}

// для генерации случайного массива
template <typename T>
void generateRandomArray(T*& arr, int32_t& size) {
    cout << "Введите размер массива: ";
    cin >> size;

    if (size <= 0) {
        throw "Ошибка: размер массива должен быть больше 0!";
    }

    arr = new T[size];
    srand(static_cast<uint32_t>(time(NULL))); 

    if (typeid(T) == typeid(int32_t)) {
        for (size_t i = 0; i < size; ++i) {
            arr[i] = rand() % 100; // числа 0-99
        }
    }
    else if (typeid(T) == typeid(double)) {
        for (size_t i = 0; i < size; ++i) {
            arr[i] = (rand() % 10000) / 100.0; // числа 0.00-99.99
        }
    }
}

// для char* (строк) 
template <>
void generateRandomArray<char*>(char**& arr, int32_t& size);

// для чтения массива из файла
template <typename T>
void readArrayFromFile(T*& arr, int32_t& size, const char* filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw "Ошибка: не удалось открыть файл!";
    }

    file >> size;

    if (size <= 0) {
        file.close();
        throw "Ошибка: некорректный размер в файле!";
    }

    arr = new T[size];

    for (size_t i = 0; i < size; ++i) {
        file >> arr[i];
    }

    file.close();
}

// для char* (строк) 
template <>
void readArrayFromFile<char*>(char**& arr, int32_t& size, const char* filename);

// для сохранения массива в файл
template <typename T>
void saveArrayToFile(T* arr, int32_t size, const char* filename) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        throw "Ошибка: не удалось создать файл!";
    }

    file << size << '\n';

    for (size_t i = 0; i < size; ++i) {
        file << arr[i] << " ";
    }

    file.close();
}

// для char* (строк) 
template <>
void saveArrayToFile<char*>(char** arr, int32_t size, const char* filename) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        throw "Ошибка: не удалось создать файл!";
    }

    file << size << '\n';

    for (size_t i = 0; i < size; ++i) {
        file << arr[i] << " ";
    }

    file.close();
}

// для вывода массива
template <typename T>
void printArray(T* arr, int32_t size) {
    if (size <= 0) {
        cout << "Массив пуст!" << '\n';
        return;
    }

    cout << "Массив (" << size << " элементов): [";
    for (size_t i = 0; i < size; ++i) {
        cout << arr[i];
        if (i < size - 1) cout << ", ";
    }
    cout << "]" << '\n';
}

// для char* (строк) 
template <>
void printArray<char*>(char** arr, int32_t size) {
    if (size <= 0) {
        cout << "Массив пуст!" << '\n';
        return;
    }

    cout << "Массив строк (" << size << " элементов):\n";
    for (size_t i = 0; i < size; ++i) {
        cout << " [" << i << "] " << arr[i] << '\n';
    }
}

// для обработки массива
template <typename T>
void processArray(T* arr, int32_t size) {
    if (size <= 0) {
        cout << "Массив пуст!\n";
        return;
    }

    if (typeid(T) == typeid(int32_t)) {
        int32_t sum = 0;
        for (size_t i = 0; i < size; ++i) {
            sum += arr[i];
        }

        double average = (double)sum / size;

        cout << "\nРезультаты обработки массива int:\n";
        cout << "  Сумма элементов: " << sum << '\n';
        cout << "  Среднее значение: " << average << '\n';
    }

    else if (typeid(T) == typeid(double)) {
        double min = arr[0];
        double max = arr[0];

        for (size_t i = 1; i < size; ++i) {
            if (arr[i] < min) min = arr[i];
            if (arr[i] > max) max = arr[i];
        }

        cout << "\nРезультаты обработки массива double:\n";
        cout << "  Минимальный элемент: " << min << '\n';
        cout << "  Максимальный элемент: " << max << '\n';
    }
}

// для char* (строк)
template <>
void processArray<char*>(char** arr, int32_t size) {
    if (size <= 0) {
        cout << "Массив пуст!\n";
        return;
    }

    int32_t maxLength = static_cast<int32_t>(strlen(arr[0]));
    int32_t maxIndex{ 0 };

    for (size_t i = 1; i < size; ++i) {
        int32_t currentLength = static_cast<int32_t>(strlen(arr[i]));
        if (currentLength > maxLength) {
            maxLength = currentLength;
            maxIndex = i;
        }
    }

    cout << "\nРезультаты обработки массива строк:\n";
    cout << "  Самая длинная строка: \"" << arr[maxIndex] << "\"\n";
    cout << "  Длина: " << maxLength << " символов\n";
}

// отчистка памяти
template <typename T>
void cleanupArray(T*& arr, int32_t size) {
    if (arr != NULL) {
        delete[] arr;
        arr = NULL;
    }
}

// для char* (строк)
template <>
void cleanupArray<char*>(char**& arr, int32_t size) {
    if (arr != NULL) {
        for (size_t i = 0; i < size; ++i) {
            delete[] arr[i];
        }
        delete[] arr;
        arr = NULL;
    }
}

// для char* (строк) 
template <>
void generateRandomArray<char*>(char**& arr, int32_t& size) {
    cout << "Введите размер массива строк: ";
    cin >> size;

    if (size <= 0) {
        throw "Ошибка: размер массива должен быть больше 0!";
    }

    arr = new char* [size];
    srand(static_cast<uint32_t>(time(NULL)));

    for (size_t i = 0; i < size; ++i) {
        int32_t len = 3 + rand() % 5; // длина 3-7 
        arr[i] = new char[len + 1];

        for (size_t j = 0; j < len; ++j) {
            arr[i][j] = 'a' + rand() % 26; // случайные буквы
        }
        arr[i][len] = '\0';
    }
}

// для char* (строк) 
template <>
void readArrayFromFile<char*>(char**& arr, int32_t& size, const char* filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw "Ошибка: не удалось открыть файл!";
    }

    file >> size;

    if (size <= 0) {
        file.close();
        throw "Ошибка: некорректный размер в файле!";
    }

    arr = new char* [size];

    for (size_t i = 0; i < size; ++i) {
        char buffer[100];
        file >> buffer;

        int32_t len = static_cast<int32_t>(strlen(buffer));
        arr[i] = new char[len + 1];
        strcpy(arr[i], buffer);
    }

    file.close();
}


// шаблон для создания матрицы
template <typename T>
T** createMatrix(int32_t rows, int32_t cols) {
    T** matrix = new T * [rows];

    for (size_t i = 0; i < rows; ++i) {
        matrix[i] = new T[cols];
        for (size_t j = 0; j < cols; ++j) {
            if (typeid(T) == typeid(int32_t)) {
                matrix[i][j] = i * cols + j + 1;
            }
            else if (typeid(T) == typeid(double)) {
                matrix[i][j] = (i * cols + j + 1) * 1.0;
            }
        }
    }

    return matrix;
}

// для char* (строк) 
template <>
char*** createMatrix<char*>(int32_t rows, int32_t cols);

// для вывода матрицы
template <typename T>
void printMatrix(T** matrix, int32_t rows, int32_t cols) {
    cout << "\nМатрица " << rows << "x" << cols << ":\n";

    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            if (typeid(T) == typeid(double)) {
                cout << fixed << setprecision(3) << setw (4) << matrix[i][j] << " ";

            }
            else {
                cout << setw(4) << matrix[i][j];
            }

        }
        cout << '\n';
    }
}

// для char* (строк) 
template <>
void printMatrix<char*>(char*** matrix, int32_t rows, int32_t cols);

// шаблон для циклического сдвига столбцов матрицы
template <typename T>
void cyclicShiftColumns(T** matrix, int32_t rows, int32_t cols, int32_t shift, bool leftShift = true) {
    if (rows <= 0 || cols <= 0) {
        throw "Ошибка: некорректные размеры матрицы!";
    }

    if (shift == 0) {
        cout << "Сдвиг равен 0, матрица не изменена!\n";
        return;
    }

    shift = shift % cols;
    if (shift < 0) {
        shift = cols + shift;
    }

    if (!leftShift) {
        shift = cols - shift;
    }

    // временная матрица для результата
    T** temp = new T * [rows];
    for (size_t i = 0; i < rows; ++i) {
        temp[i] = new T[cols];
    }

    // сдвига выполнение
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            int32_t newCol = (j + shift) % cols;
            temp[i][newCol] = matrix[i][j];
        }
    }

    // копирование обратно
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            matrix[i][j] = temp[i][j];
        }
    }

    for (size_t i = 0; i < rows; ++i) {
        delete[] temp[i];
    }
    delete[] temp;
}

// для char* (строк) 
template <>
void cyclicShiftColumns<char*>(char*** matrix, int32_t rows, int32_t cols, int32_t shift, bool leftShift);

template <typename T>
void cleanupMatrix(T**& matrix, int32_t rows, int32_t cols) {
    if (matrix != NULL) {
        for (size_t i = 0; i < rows; ++i) {
            delete[] matrix[i];
        }
        delete[] matrix;
        matrix = NULL;
    }
}

// для char* (строк) 
template <>
void cleanupMatrix<char*>(char***& matrix, int32_t rows, int32_t cols);


template <>
char*** createMatrix<char*>(int32_t rows, int32_t cols) {
    char*** matrix = new char** [rows];

    for (size_t i = 0; i < rows; ++i) {
        matrix[i] = new char* [cols];
        for (size_t j = 0; j < cols; ++j) {
            matrix[i][j] = new char[10];
            sprintf(matrix[i][j], "S%d-%d", i + 1, j + 1);
        }
    }

    return matrix;
}

//  для char* (строк) для print32_tMatrix
template <>
void printMatrix<char*>(char*** matrix, int32_t rows, int32_t cols) {
    cout << "\nМатрица строк " << rows << "x" << cols << ":\n";

    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            cout << matrix[i][j] << " ";
        }
        cout << '\n';
    }
}

// для char* (строк) 
template <>
void cyclicShiftColumns<char*>(char*** matrix, int32_t rows, int32_t cols, int32_t shift, bool leftShift) {
    if (rows <= 0 || cols <= 0) {
        throw "Ошибка: некорректные размеры матрицы!";
    }

    if (shift == 0) {
        cout << "Сдвиг равен 0, матрица не изменена!\n";
        return;
    }

    shift = shift % cols;
    if (shift < 0) {
        shift = cols + shift;
    }

    if (!leftShift) {
        shift = cols - shift;
    }

    // временная матрица для результата
    char*** temp = new char** [rows];
    for (size_t i = 0; i < rows; ++i) {
        temp[i] = new char* [cols];
        for (size_t j = 0; j < cols; ++j) {
            temp[i][j] = new char[10];
        }
    }

    // выполнение сдвига
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            int32_t newCol = (j + shift) % cols;
            strcpy(temp[i][newCol], matrix[i][j]);
        }
    }

    // копирование обратно
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            strcpy(matrix[i][j], temp[i][j]);
        }
    }

    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            delete[] temp[i][j];
        }
        delete[] temp[i];
    }
    delete[] temp;
}

// для char* (строк) 
template <>
void cleanupMatrix<char*>(char***& matrix, int32_t rows, int32_t cols) {
    if (matrix != NULL) {
        for (size_t i = 0; i < rows; ++i) {
            for (size_t j = 0; j < cols; ++j) {
                delete[] matrix[i][j];
            }
            delete[] matrix[i];
        }
        delete[] matrix;
        matrix = NULL;
    }
}

template <typename T>
void saveMatrixToFile(T** matrix, int32_t rows, int32_t cols, const char* filename) {
    std::ofstream file(filename); 

    if (!file.is_open()) {
        throw "Ошибка: не удалось создать файл для сохранения результатов!";
    }

    file << "Матрица " << rows << "x" << cols << " после сдвига:\n";
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            file << fixed << setprecision(2) << matrix[i][j] << " ";
        }
        file << '\n';
    }

    file.close();
}

// для строк
template <>
void saveMatrixToFile<char*>(char*** matrix, int32_t rows, int32_t cols, const char* filename) {
    std::ofstream file(filename, std::ios::app); 

    if (!file.is_open()) {
        throw "Ошибка: не удалось создать файл для сохранения результатов!";
    }

    file << "Матрица строк " << rows << "x" << cols << " после сдвига:\n";
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            file << matrix[i][j] << " ";
        }
        file << '\n';
    }

    file.close();
}




int32_t main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<uint32_t>(time(NULL)));

    while (true) {
        cout << "\nГЛАВНОЕ МЕНЮ\n";
        cout << "1. Работа с массивами\n";
        cout << "2. Работа с матрицами\n";
        cout << "Выберите: ";

        int32_t choice{};
        cin >> choice;

        if (choice == 1) {
            // Работа с массивами
            cout << "\nРАБОТА С МАССИВАМИ\n";
            cout << "Выберите тип массива:\n";
            cout << "1. Массив int\n";
            cout << "2. Массив double\n";
            cout << "3. Массив строк\n";
            cout << "Выберите: ";

            int32_t arrayType{};
            cin >> arrayType;

            cout << "\nВыберите способ ввода:\n";
            cout << "1. Ввод с клавиатуры\n";
            cout << "2. Случайная генерация\n";
            cout << "3. Чтение из файла\n";
            cout << "Выберите: ";

            int32_t inputMethod{};
            cin >> inputMethod;

            try {
                // Массив int
                if (arrayType == 1) {
                    int32_t* arr = NULL;
                    int32_t size{ 0 };

                    if (inputMethod == 1) {
                        inputArray(arr, size);
                    }
                    else if (inputMethod == 2) {
                        generateRandomArray(arr, size);
                    }
                    else if (inputMethod == 3) {
                        readArrayFromFile(arr, size, "int_data.txt");
                    }

                    printArray(arr, size);
                    processArray(arr, size);

                    cout << "\nСохранить исходный массив в файл? (y/n): ";
                    char saveChoice{};
                    cin >> saveChoice;

                    if (saveChoice == 'y' || saveChoice == 'Y') {
                        saveArrayToFile(arr, size, "int_data.txt");
                        cout << "Исходный массив сохранен в файл 'int_data.txt'\n";
                    }

                    cleanupArray(arr, size);
                }
                // Массив double
                else if (arrayType == 2) {
                    double* arr = NULL;
                    int32_t size{ 0 };

                    if (inputMethod == 1) {
                        inputArray(arr, size);
                    }
                    else if (inputMethod == 2) {
                        generateRandomArray(arr, size);
                    }
                    else if (inputMethod == 3) {
                        readArrayFromFile(arr, size, "double_data.txt");
                    }

                    printArray(arr, size);
                    processArray(arr, size);

                    cout << "\nСохранить исходный массив в файл? (y/n): ";
                    char saveChoice {};
                    cin >> saveChoice;

                    if (saveChoice == 'y' || saveChoice == 'Y') {
                        saveArrayToFile(arr, size, "double_data.txt");
                        cout << "Исходный массив сохранен в файл 'double_data.txt'\n";
                    }

                    cleanupArray(arr, size);
                }
                // Массив строк
                else if (arrayType == 3) {
                    char** arr = NULL;
                    int32_t size{ 0 };

                    if (inputMethod == 1) {
                        cout << "Для строк используем генерацию\n";
                        generateRandomArray(arr, size);
                    }
                    else if (inputMethod == 2) {
                        generateRandomArray(arr, size);
                    }
                    else if (inputMethod == 3) {
                        readArrayFromFile(arr, size, "string_data.txt");
                    }

                    printArray(arr, size);
                    processArray(arr, size);

                    cout << "\nСохранить исходный массив в файл? (y/n): ";
                    char saveChoice{};
                    cin >> saveChoice;

                    if (saveChoice == 'y' || saveChoice == 'Y') {
                        saveArrayToFile(arr, size, "string_data.txt");
                        cout << "Исходный массив сохранен в файл 'string_data.txt'\n";
                    }

                    cleanupArray(arr, size);
                }
            }
            catch (const char* msg) {
                cout << "ОШИБКА: " << msg << '\n';
            }
        }
        else if (choice == 2) {
            // Работа с матрицами
            cout << "\nРАБОТА С МАТРИЦАМИ\n";
            cout << "Выберите тип матрицы:\n";
            cout << "1. Матрица int\n";
            cout << "2. Матрица double\n";
            cout << "3. Матрица строк\n";
            cout << "Выберите: ";

            int32_t matrixType{};
            cin >> matrixType;

            int32_t rows;
            int32_t cols;
            cout << "Введите количество строк: ";
            cin >> rows;
            cout << "Введите количество столбцов: ";
            cin >> cols;

            if (rows <= 0 || cols <= 0) {
                cout << "Ошибка: некорректные размеры матрицы!\n";
                continue;
            }

            try {
                // Матрица int
                if (matrixType == 1) {
                    int32_t** matrix = createMatrix<int32_t>(rows, cols);
                    cout << "\nИсходная матрица:\n";
                    printMatrix(matrix, rows, cols);

                    int32_t shift{};
                    cout << "\nВведите величину сдвига: ";
                    cin >> shift;

                    char direction{};
                    cout << "Сдвиг влево? (y/n): ";
                    cin >> direction;

                    cyclicShiftColumns(matrix, rows, cols, shift, direction == 'y');

                    cout << "\nМатрица после сдвига:\n";
                    printMatrix(matrix, rows, cols);
                    cout << "\nСохранить результаты в файл? (y/n): ";
                    char saveResults{};
                    cin >> saveResults;
                    if (saveResults == 'y' || saveResults == 'Y') {
                        try {
                            saveMatrixToFile(matrix, rows, cols, "matrix_results.txt");
                            cout << "Результаты сохранены в файл 'matrix_results.txt'\n";
                        }
                        catch (const char* msg) {
                            cout << "ОШИБКА при сохранении: " << msg << '\n';
                        }
                    }

                    cleanupMatrix(matrix, rows, cols);
                }
                // Матрица double
                else if (matrixType == 2) {
                    double** matrix = createMatrix<double>(rows, cols);
                    cout << "\nИсходная матрица:\n";
                    printMatrix(matrix, rows, cols);

                    int32_t shift{};
                    cout << "\nВведите величину сдвига: ";
                    cin >> shift;

                    char direction{};
                    cout << "Сдвиг влево? (y/n): ";
                    cin >> direction;

                    cyclicShiftColumns(matrix, rows, cols, shift, direction == 'y');

                    cout << "\nМатрица после сдвига:\n";
                    printMatrix(matrix, rows, cols);
                    cout << "\nСохранить результаты в файл? (y/n): ";
                    char saveResults{};
                    cin >> saveResults;
                    if (saveResults == 'y' || saveResults == 'Y') {
                        try {
                            saveMatrixToFile(matrix, rows, cols, "matrix_results.txt");
                            cout << "Результаты сохранены в файл 'matrix_results.txt'\n";
                        }
                        catch (const char* msg) {
                            cout << "ОШИБКА при сохранении: " << msg << '\n';
                        }
                    }

                    cleanupMatrix(matrix, rows, cols);
                }
                // Матрица строк
                else if (matrixType == 3) {
                    char*** matrix = createMatrix<char*>(rows, cols);
                    cout << "\nИсходная матрица:\n";
                    printMatrix(matrix, rows, cols);

                    int32_t shift{};
                    cout << "\nВведите величину сдвига: ";
                    cin >> shift;

                    char direction{};
                    cout << "Сдвиг влево? (y/n): ";
                    cin >> direction;

                    cyclicShiftColumns(matrix, rows, cols, shift, direction == 'y');

                    cout << "\nМатрица после сдвига:\n";
                    printMatrix(matrix, rows, cols);

                    cout << "\nСохранить результаты в файл? (y/n): ";
                    char saveResults{};
                    cin >> saveResults;
                    if (saveResults == 'y' || saveResults == 'Y') {
                        try {
                            saveMatrixToFile(matrix, rows, cols, "matrix_results.txt");
                            cout << "Результаты сохранены в файл 'matrix_results.txt'\n";
                        }
                        catch (const char* msg) {
                            cout << "ОШИБКА при сохранении: " << msg << '\n';
                        }
                    }

                    cleanupMatrix(matrix, rows, cols);
                }
            }
            catch (const char* msg) {
                cout << "ОШИБКА: " << msg << '\n';
            }
        }
        return 0;
    }
}