#ifndef PART3_DYNAMIC_H
#define PART3_DYNAMIC_H

// Заполняет динамический массив случайными числами
void fillDynamicArray(int* arr, int size);

// Выводит динамический массив
void printDynamicArray(int* arr, int size);

// Находит среднее значение (последовательно)
double calculateAverageSequential(int* arr, int size);

// Находит среднее значение (параллельно с OpenMP)
double calculateAverageParallel(int* arr, int size);

// Демонстрация части 3
void runPart3();

#endif
