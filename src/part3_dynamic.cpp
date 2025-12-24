// Подключаем наш заголовочный файл
#include "part3_dynamic.h"

// Подключаем OpenMP для параллельного программирования
#include <omp.h>

// Подключаем нужные библиотеки
#include <chrono>    // для измерения времени
#include <iostream>  // для вывода на экран
#include <random>    // для генерации случайных чисел

// Заполняет динамический массив случайными числами от 1 до 100
// arr - указатель на массив
// size - размер массива
void fillDynamicArray(int* arr, int size) {
    // Создаём генератор случайных чисел
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 100);

    // Проходим по всему массиву
    for (int i = 0; i < size; i++) {
        arr[i] = dis(gen);  // записываем случайное число
    }
}

// Выводит динамический массив на экран
void printDynamicArray(int* arr, int size) {
    std::cout << "Массив: [";

    for (int i = 0; i < size; i++) {
        std::cout << arr[i];

        // Если не последний элемент - ставим запятую
        if (i < size - 1) {
            std::cout << ", ";
        }
    }

    std::cout << "]" << std::endl;
}

// Считает среднее значение ПОСЛЕДОВАТЕЛЬНО (обычный способ)
double calculateAverageSequential(int* arr, int size) {
    // Используем long long чтобы сумма не переполнилась
    // (int может переполниться если много больших чисел складывать)
    long long sum = 0;

    // Складываем все элементы
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }

    // Делим сумму на количество элементов
    // static_cast<double> нужен чтобы результат был дробным
    return static_cast<double>(sum) / size;
}

// Считает среднее значение ПАРАЛЛЕЛЬНО (с OpenMP)
// На больших массивах работает быстрее
double calculateAverageParallel(int* arr, int size) {
    long long sum = 0;

// Эта директива говорит OpenMP разделить цикл между потоками
// reduction(+:sum) - каждый поток считает свою часть суммы,
// а потом все части складываются вместе
#pragma omp parallel for reduction(+ : sum)
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }

    // Делим сумму на количество
    return static_cast<double>(sum) / size;
}

// Главная функция третьей части
void runPart3() {
    // Размер маленького массива для демонстрации
    const int N = 15;

    // ===== СОЗДАНИЕ ДИНАМИЧЕСКОГО МАССИВА =====
    // Динамический массив создаётся через new
    // Это выделяет память во время работы программы
    std::cout << "Создание динамического массива размером " << N << std::endl;

    // new int[N] - создаёт массив из N целых чисел
    // arr - это указатель на первый элемент
    int* arr = new int[N];

    // Заполняем массив случайными числами
    fillDynamicArray(arr, N);

    // Выводим массив чтобы посмотреть что там
    printDynamicArray(arr, N);

    // ===== ПОСЛЕДОВАТЕЛЬНЫЙ ПОДСЧЁТ =====
    double avgSeq = calculateAverageSequential(arr, N);
    std::cout << "\n[Последовательно] Среднее значение: " << avgSeq << std::endl;

    // ===== ПАРАЛЛЕЛЬНЫЙ ПОДСЧЁТ =====
    double avgPar = calculateAverageParallel(arr, N);
    std::cout << "[Параллельно] Среднее значение: " << avgPar << std::endl;

    // ===== ОСВОБОЖДЕНИЕ ПАМЯТИ =====
    // Это очень важно! После работы с динамическим массивом надо освободить память
    // Если не сделать delete[] - будет утечка памяти
    delete[] arr;  // обязательно delete[] для массивов, не просто delete!
    std::cout << "\nПамять освобождена!" << std::endl;

    // ===== ТЕСТ НА БОЛЬШОМ МАССИВЕ =====
    // На маленьком массиве разница не видна
    // Давай создадим массив на 10 миллионов элементов
    std::cout << "\n--- Тест на большом массиве (10 000 000 элементов) ---" << std::endl;

    const int bigSize = 10000000;  // 10 миллионов

    // Создаём большой массив
    int* bigArr = new int[bigSize];

    // Заполняем случайными числами
    fillDynamicArray(bigArr, bigSize);

    // Тестируем последовательный метод
    auto startSeq = std::chrono::high_resolution_clock::now();
    avgSeq = calculateAverageSequential(bigArr, bigSize);
    auto endSeq = std::chrono::high_resolution_clock::now();
    auto durationSeq = std::chrono::duration_cast<std::chrono::milliseconds>(endSeq - startSeq);

    // Тестируем параллельный метод
    auto startPar = std::chrono::high_resolution_clock::now();
    avgPar = calculateAverageParallel(bigArr, bigSize);
    auto endPar = std::chrono::high_resolution_clock::now();
    auto durationPar = std::chrono::duration_cast<std::chrono::milliseconds>(endPar - startPar);

    // Выводим результаты
    // Тут видно что параллельный метод быстрее!
    std::cout << "Последовательно: среднее = " << avgSeq;
    std::cout << ", время = " << durationSeq.count() << " мс" << std::endl;

    std::cout << "Параллельно: среднее = " << avgPar;
    std::cout << ", время = " << durationPar.count() << " мс" << std::endl;

    // Не забываем освободить память!
    delete[] bigArr;
    std::cout << "Память освобождена!" << std::endl;
}
