#include <iostream>
#include <string>
#include <ctime>
#include <fstream>
#include <windows.h>

struct Node {
    int data;
    Node* next;
};

struct Queue {
    Node* head = nullptr;
    Node* tail = nullptr;
};


bool isEmpty(const Queue& q) {
    return q.head == nullptr;
}

void enqueue(Queue& q, int value) {
    Node* newNode = new Node{ value, nullptr };
    if (isEmpty(q)) {
        q.head = q.tail = newNode;
    }
    else {
        q.tail->next = newNode;
        q.tail = newNode;
    }
}

int dequeue(Queue& q) {
    if (isEmpty(q)) return -1;
    Node* temp = q.head;
    int value = temp->data;
    q.head = q.head->next;
    if (q.head == nullptr) q.tail = nullptr;
    delete temp;
    return value;
}

void buildQueueFromFile(Queue& q, std::string filename) {
    std::ifstream file(filename);
    int value;
    if (file.is_open()) {
        while (file >> value) {
            enqueue(q, value);
        }
        file.close();
    }
}

void printQueue(const Queue& q, std::string message) {
    std::cout << message << ": ";
    if (isEmpty(q)) {
        std::cout << "porozhnia"; 
    }
    else {
        Node* curr = q.head;
        while (curr) {
            std::cout << "[" << curr->data << "] ";
            curr = curr->next;
        }
    }
    std::cout << std::endl;
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand((unsigned)time(0));
    Queue myQueue;

    int n, val;
    std::cout << "Скільки елементів? ";
    std::cin >> n;
    for (int i = 0; i < n; i++) {
        std::cout << "Елемент " << i + 1 << ": ";
        std::cin >> val;
        enqueue(myQueue, val);
    }

    printQueue(myQueue, "\nПочаткова черга");

    int steps;
    std::cout << "\nКількість випадкових кроків: ";
    std::cin >> steps;

    for (int i = 0; i < steps; i++) {
        int action = rand() % 2;
        if (action == 0) {
            std::cout << "Крок " << i + 1 << " (Ген. 0) -> Видаляємо: ";
            if (!isEmpty(myQueue)) {
                std::cout << dequeue(myQueue) << std::endl;
            }
            else {
                std::cout << "черга порожня" << std::endl;
            }
        }
        else {
            std::cout << "Крок " << i + 1 << " (Ген. 1) -> Додаємо. Введіть число: ";
            std::cin >> val;
            enqueue(myQueue, val);
        }
    }

    printQueue(myQueue, "\nРезультат перетворення");

    return 0;
}