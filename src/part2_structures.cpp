// Подключаем наш заголовочный файл
#include "part2_structures.h"

// Подключаем OpenMP для параллельного программирования
#include <omp.h>

// Для вывода на экран
#include <iostream>

// ============================================================
// ОДНОСВЯЗНЫЙ СПИСОК
// Это структура где каждый элемент знает только про следующий
// Как цепочка: 10 -> 20 -> 30 -> конец
// ============================================================

// Конструктор - вызывается когда создаём список
// В начале список пустой, поэтому head равен nullptr (ничего нет)
LinkedList::LinkedList() : head(nullptr) {
}

// Деструктор - вызывается когда список удаляется
// Надо освободить память от всех узлов, иначе будет утечка памяти
LinkedList::~LinkedList() {
    // Пока есть узлы - удаляем их
    while (head != nullptr) {
        Node* temp = head;  // запоминаем текущий узел
        head = head->next;  // переходим к следующему
        delete temp;        // удаляем запомненный узел
    }
}

// Добавляет новый элемент в конец списка
void LinkedList::add(int value) {
    // Создаём новый узел с нашим значением
    Node* newNode = new Node(value);

    // Если список пустой - новый узел становится первым
    if (head == nullptr) {
        head = newNode;
    } else {
        // Иначе надо дойти до конца списка
        Node* current = head;

        // Идём пока не дойдём до последнего узла
        while (current->next != nullptr) {
            current = current->next;
        }

        // Присоединяем новый узел к последнему
        current->next = newNode;
    }
}

// Удаляет элемент с заданным значением
// Возвращает true если удалили, false если не нашли
bool LinkedList::remove(int value) {
    // Если список пустой - нечего удалять
    if (head == nullptr) {
        return false;
    }

    // Если надо удалить первый элемент
    if (head->data == value) {
        Node* temp = head;  // запоминаем первый узел
        head = head->next;  // голова теперь указывает на второй
        delete temp;        // удаляем старый первый
        return true;
    }

    // Ищем узел который надо удалить
    Node* current = head;

    // Идём пока не найдём или не дойдём до конца
    while (current->next != nullptr && current->next->data != value) {
        current = current->next;
    }

    // Если нашли - удаляем
    if (current->next != nullptr) {
        Node* temp = current->next;  // запоминаем узел для удаления
        current->next = current->next->next;  // перепрыгиваем через него
        delete temp;                          // удаляем
        return true;
    }

    // Не нашли такого элемента
    return false;
}

// Ищет элемент в списке
// Возвращает true если нашли, false если нет
bool LinkedList::search(int value) {
    Node* current = head;

    // Проходим по всем узлам
    while (current != nullptr) {
        // Если нашли - возвращаем true
        if (current->data == value) {
            return true;
        }
        current = current->next;
    }

    // Прошли весь список и не нашли
    return false;
}

// Выводит список на экран
void LinkedList::print() {
    std::cout << "Список: ";
    Node* current = head;

    // Проходим по всем узлам и выводим
    while (current != nullptr) {
        std::cout << current->data;

        // Если есть следующий - рисуем стрелочку
        if (current->next != nullptr) {
            std::cout << " -> ";
        }

        current = current->next;
    }
    std::cout << std::endl;
}

// ============================================================
// СТЕК
// Работает по принципу LIFO - последний вошёл, первый вышел
// Как стопка тарелок - кладёшь сверху и берёшь сверху
// ============================================================

// Конструктор - в начале стек пустой
Stack::Stack() : top(nullptr) {
}

// Деструктор - удаляем все элементы
Stack::~Stack() {
    while (!isEmpty()) {
        pop();  // просто вызываем pop пока стек не опустеет
    }
}

// Добавляет элемент на вершину стека
void Stack::push(int value) {
    // Создаём новый узел
    Node* newNode = new Node(value);

    // Новый узел указывает на текущую вершину
    newNode->next = top;

    // Теперь новый узел - это вершина
    top = newNode;
}

// Удаляет элемент с вершины и возвращает его значение
int Stack::pop() {
    // Если стек пустой - ошибка
    if (isEmpty()) {
        std::cout << "Ошибка: стек пуст!" << std::endl;
        return -1;
    }

    Node* temp = top;        // запоминаем вершину
    int value = temp->data;  // запоминаем значение
    top = top->next;         // вершина теперь следующий элемент
    delete temp;             // удаляем старую вершину

    return value;  // возвращаем значение
}

// Проверяет пустой ли стек
bool Stack::isEmpty() {
    return top == nullptr;  // если вершины нет - стек пустой
}

// Выводит стек на экран
void Stack::print() {
    std::cout << "Стек (вершина слева): ";
    Node* current = top;

    while (current != nullptr) {
        std::cout << current->data;

        if (current->next != nullptr) {
            std::cout << " | ";
        }

        current = current->next;
    }
    std::cout << std::endl;
}

// ============================================================
// ОЧЕРЕДЬ
// Работает по принципу FIFO - первый вошёл, первый вышел
// Как очередь в магазине - кто первый пришёл, тот первый обслуживается
// ============================================================

// Конструктор - в начале очередь пустая
Queue::Queue() : front(nullptr), rear(nullptr) {
}

// Деструктор - удаляем все элементы
Queue::~Queue() {
    while (!isEmpty()) {
        dequeue();
    }
}

// Добавляет элемент в конец очереди
void Queue::enqueue(int value) {
    // Создаём новый узел
    Node* newNode = new Node(value);

    // Если очередь пустая - новый узел и начало и конец
    if (isEmpty()) {
        front = rear = newNode;
    } else {
        // Иначе добавляем в конец
        rear->next = newNode;  // старый последний указывает на новый
        rear = newNode;        // теперь новый - последний
    }
}

// Удаляет элемент из начала очереди и возвращает его значение
int Queue::dequeue() {
    // Если очередь пустая - ошибка
    if (isEmpty()) {
        std::cout << "Ошибка: очередь пуста!" << std::endl;
        return -1;
    }

    Node* temp = front;      // запоминаем первый элемент
    int value = temp->data;  // запоминаем значение
    front = front->next;     // первым становится следующий

    // Если очередь опустела - rear тоже надо обнулить
    if (front == nullptr) {
        rear = nullptr;
    }

    delete temp;  // удаляем старый первый элемент

    return value;
}

// Проверяет пустая ли очередь
bool Queue::isEmpty() {
    return front == nullptr;
}

// Выводит очередь на экран
void Queue::print() {
    std::cout << "Очередь (начало слева): ";
    Node* current = front;

    while (current != nullptr) {
        std::cout << current->data;

        if (current->next != nullptr) {
            std::cout << " <- ";
        }

        current = current->next;
    }
    std::cout << std::endl;
}

// ============================================================
// ДЕМОНСТРАЦИЯ - тут показываем как всё работает
// ============================================================

void runPart2() {
    // ===== ТЕСТИРУЕМ ОДНОСВЯЗНЫЙ СПИСОК =====
    std::cout << "=== Односвязный список ===" << std::endl;

    LinkedList list;  // создаём пустой список

    // Добавляем элементы
    list.add(10);
    list.add(20);
    list.add(30);
    list.print();  // должно быть: 10 -> 20 -> 30

    // Проверяем поиск
    std::cout << "Поиск 20: " << (list.search(20) ? "найден" : "не найден") << std::endl;
    std::cout << "Поиск 50: " << (list.search(50) ? "найден" : "не найден") << std::endl;

    // Удаляем элемент
    std::cout << "Удаляем 20..." << std::endl;
    list.remove(20);
    list.print();  // должно быть: 10 -> 30

    // ===== ТЕСТИРУЕМ СТЕК =====
    std::cout << "\n=== Стек ===" << std::endl;

    Stack stack;  // создаём пустой стек

    // Добавляем элементы
    stack.push(1);
    stack.push(2);
    stack.push(3);
    stack.print();  // должно быть: 3 | 2 | 1 (3 на вершине)

    // Удаляем элемент с вершины
    std::cout << "Pop: " << stack.pop() << std::endl;  // должно вернуть 3
    stack.print();                                     // должно быть: 2 | 1

    std::cout << "Стек пуст? " << (stack.isEmpty() ? "Да" : "Нет") << std::endl;

    // ===== ТЕСТИРУЕМ ОЧЕРЕДЬ =====
    std::cout << "\n=== Очередь ===" << std::endl;

    Queue queue;  // создаём пустую очередь

    // Добавляем элементы
    queue.enqueue(100);
    queue.enqueue(200);
    queue.enqueue(300);
    queue.print();  // должно быть: 100 <- 200 <- 300

    // Удаляем элемент из начала
    std::cout << "Dequeue: " << queue.dequeue() << std::endl;  // должно вернуть 100
    queue.print();                                             // должно быть: 200 <- 300

    std::cout << "Очередь пуста? " << (queue.isEmpty() ? "Да" : "Нет") << std::endl;

    // ===== ПАРАЛЛЕЛЬНОЕ ДОБАВЛЕНИЕ =====
    // Показываем как можно добавлять элементы параллельно
    std::cout << "\n=== Параллельное добавление в список ===" << std::endl;

    LinkedList parallelList;

// ordered нужен чтобы элементы добавлялись по порядку
// без него порядок будет случайный
#pragma omp parallel for ordered
    for (int i = 0; i < 5; i++) {
#pragma omp ordered
        {
            parallelList.add(i * 10);
            // Выводим какой поток добавил элемент
            std::cout << "Поток " << omp_get_thread_num() << " добавил: " << i * 10 << std::endl;
        }
    }

    parallelList.print();
}
