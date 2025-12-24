// Подключаем наш заголовочный файл с объявлениями функций
#include "part1_arrays.h"

// Подключаем OpenMP для параллельного программирования
#include <omp.h>

// Подключаем библиотеки которые нам нужны
#include <chrono>    // для измерения времени
#include <climits>   // тут есть INT_MAX и INT_MIN
#include <iostream>  // для вывода на экран
#include <random>    // для генерации случайных чисел
#include <vector>  // для использования векторов (динамических массивов)

// Функция которая заполняет массив случайными числами от 1 до 100
void fillArray(std::vector<int>& arr) {
    // Создаём генератор случайных чисел
    std::random_device rd;                        // это источник случайности
    std::mt19937 gen(rd());                       // это сам генератор
    std::uniform_int_distribution<> dis(1, 100);  // числа будут от 1 до 100

    // Проходим по всему массиву и заполняем случайными числами
    for (size_t i = 0; i < arr.size(); i++) {
        arr[i] = dis(gen);  // записываем случайное число в ячейку
    }
}

// Функция которая выводит массив на экран
void printArray(const std::vector<int>& arr) {
    std::cout << "Массив: [";

    // Проходим по всем элементам и выводим их
    for (size_t i = 0; i < arr.size(); i++) {
        std::cout << arr[i];  // выводим элемент

        // Если это не последний элемент - ставим запятую
        if (i < arr.size() - 1) {
            std::cout << ", ";
        }
    }

    std::cout << "]" << std::endl;  // закрываем скобку и переходим на новую строку
}

// Функция для поиска минимума и максимума БЕЗ параллелизации
// Это обычный последовательный способ
void findMinMaxSequential(const std::vector<int>& arr, int& minVal, int& maxVal) {
    // Сначала ставим минимум как самое большое число
    // А максимум как самое маленькое
    // Потом будем их менять когда найдём лучше
    minVal = INT_MAX;  // это самое большое возможное число
    maxVal = INT_MIN;  // это самое маленькое возможное число

    // Проходим по всем элементам массива
    for (size_t i = 0; i < arr.size(); i++) {
        // Если текущий элемент меньше минимума - обновляем минимум
        if (arr[i] < minVal) {
            minVal = arr[i];
        }
        // Если текущий элемент больше максимума - обновляем максимум
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
}

// Функция для поиска минимума и максимума С ПАРАЛЛЕЛИЗАЦИЕЙ через OpenMP
// Это работает быстрее на больших массивах потому что использует несколько ядер процессора
void findMinMaxParallel(const std::vector<int>& arr, int& minVal, int& maxVal) {
    // Так же ставим начальные значения
    minVal = INT_MAX;
    maxVal = INT_MIN;

// Эта директива говорит OpenMP что цикл надо разделить между потоками
// reduction(min:minVal) - каждый поток ищет свой минимум, потом они объединяются
// reduction(max:maxVal) - то же самое для максимума
#pragma omp parallel for reduction(min : minVal) reduction(max : maxVal)
    for (size_t i = 0; i < arr.size(); i++) {
        if (arr[i] < minVal) {
            minVal = arr[i];
        }
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
}

// Главная функция первой части - тут всё запускается
void runPart1() {
    // Создаём массив из 20 элементов
    const int N = 20;
    std::vector<int> arr(N);  // вектор это как массив, только удобнее

    // Заполняем массив случайными числами
    fillArray(arr);

    // Выводим массив на экран чтобы посмотреть что там
    printArray(arr);

    // Переменные для хранения результатов
    int minSeq, maxSeq;  // для последовательного метода
    int minPar, maxPar;  // для параллельного метода

    // ===== ПОСЛЕДОВАТЕЛЬНОЕ ВЫПОЛНЕНИЕ =====

    // Засекаем время начала
    auto startSeq = std::chrono::high_resolution_clock::now();

    // Ищем минимум и максимум обычным способом
    findMinMaxSequential(arr, minSeq, maxSeq);

    // Засекаем время окончания
    auto endSeq = std::chrono::high_resolution_clock::now();

    // Считаем сколько времени прошло (в наносекундах)
    auto durationSeq = std::chrono::duration_cast<std::chrono::nanoseconds>(endSeq - startSeq);

    // Выводим результаты
    std::cout << "\n[Последовательно]" << std::endl;
    std::cout << "Минимум: " << minSeq << ", Максимум: " << maxSeq << std::endl;
    std::cout << "Время: " << durationSeq.count() << " нс" << std::endl;

    // ===== ПАРАЛЛЕЛЬНОЕ ВЫПОЛНЕНИЕ =====

    // Засекаем время
    auto startPar = std::chrono::high_resolution_clock::now();

    // Ищем минимум и максимум параллельно (с OpenMP)
    findMinMaxParallel(arr, minPar, maxPar);

    // Засекаем время окончания
    auto endPar = std::chrono::high_resolution_clock::now();

    // Считаем время
    auto durationPar = std::chrono::duration_cast<std::chrono::nanoseconds>(endPar - startPar);

    // Выводим результаты
    std::cout << "\n[Параллельно (OpenMP)]" << std::endl;
    std::cout << "Минимум: " << minPar << ", Максимум: " << maxPar << std::endl;
    std::cout << "Время: " << durationPar.count() << " нс" << std::endl;

    // ===== ТЕСТ НА БОЛЬШОМ МАССИВЕ =====
    // На маленьком массиве разницу не видно, поэтому делаем большой тест

    std::cout << "\n--- Тест на большом массиве (1 000 000 элементов) ---" << std::endl;

    // Создаём массив на миллион элементов
    std::vector<int> bigArr(1000000);
    fillArray(bigArr);

    // Тестируем последовательный метод
    startSeq = std::chrono::high_resolution_clock::now();
    findMinMaxSequential(bigArr, minSeq, maxSeq);
    endSeq = std::chrono::high_resolution_clock::now();
    // Тут уже в микросекундах меряем, наносекунды слишком мелкие
    durationSeq = std::chrono::duration_cast<std::chrono::microseconds>(endSeq - startSeq);

    // Тестируем параллельный метод
    startPar = std::chrono::high_resolution_clock::now();
    findMinMaxParallel(bigArr, minPar, maxPar);
    endPar = std::chrono::high_resolution_clock::now();
    durationPar = std::chrono::duration_cast<std::chrono::microseconds>(endPar - startPar);

    // Выводим сравнение - тут видно что параллельный быстрее
    std::cout << "Последовательно: " << durationSeq.count() << " мкс" << std::endl;
    std::cout << "Параллельно: " << durationPar.count() << " мкс" << std::endl;
}
