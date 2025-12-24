#ifndef PART1_ARRAYS_H
#define PART1_ARRAYS_H

#include <vector>

// Заполняет массив случайными числами от 1 до 100
void fillArray(std::vector<int>& arr);

// Выводит массив на экран
void printArray(const std::vector<int>& arr);

// Находит минимум и максимум (последовательно)
void findMinMaxSequential(const std::vector<int>& arr, int& minVal, int& maxVal);

// Находит минимум и максимум (параллельно с OpenMP)
void findMinMaxParallel(const std::vector<int>& arr, int& minVal, int& maxVal);

// Демонстрация части 1
void runPart1();

#endif
