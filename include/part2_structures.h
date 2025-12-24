#ifndef PART2_STRUCTURES_H
#define PART2_STRUCTURES_H

#include <iostream>

// ============ ОДНОСВЯЗНЫЙ СПИСОК ============
struct Node {
    int data;
    Node* next;

    Node(int val) : data(val), next(nullptr) {
    }
};

class LinkedList {
   private:
    Node* head;

   public:
    LinkedList();
    ~LinkedList();

    void add(int value);     // Добавить элемент
    bool remove(int value);  // Удалить элемент
    bool search(int value);  // Найти элемент
    void print();            // Вывести список
};

// ============ СТЕК ============
class Stack {
   private:
    Node* top;

   public:
    Stack();
    ~Stack();

    void push(int value);  // Добавить элемент
    int pop();             // Удалить и вернуть элемент
    bool isEmpty();        // Проверка на пустоту
    void print();          // Вывести стек
};

// ============ ОЧЕРЕДЬ ============
class Queue {
   private:
    Node* front;
    Node* rear;

   public:
    Queue();
    ~Queue();

    void enqueue(int value);  // Добавить в конец
    int dequeue();            // Удалить из начала
    bool isEmpty();           // Проверка на пустоту
    void print();             // Вывести очередь
};

// Демонстрация части 2
void runPart2();

#endif
