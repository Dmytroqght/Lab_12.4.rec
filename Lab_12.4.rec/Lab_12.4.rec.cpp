// Lab_12.4.rec.cpp
// Ганжа Дмитро
// Лабораторна робота #12.4.rec
// Опрацювання кільцевого однонаправленого списку.
// Варіант 11
#include <iostream>
#include <windows.h>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

void appendNodeHelper(Node* current, Node* head, int value) {
    if (current->next == head) {
        Node* newNode = createNode(value);
        current->next = newNode;
        newNode->next = head; // Замикаємо кільце
        return;
    }
    appendNodeHelper(current->next, head, value);
}

void appendNode(Node*& head, int value) {
    if (head == nullptr) {
        head = createNode(value);
        head->next = head;
    }
    else {
        appendNodeHelper(head, head, value);
    }
}

void printListHelper(Node* current, Node* head) {
    cout << current->data << " ";

    if (current->next == head) {
        cout << endl;
        return;
    }
    printListHelper(current->next, head);
}

void printList(Node* head) {
    if (head == nullptr) {
        cout << "Список порожнiй." << endl;
        return;
    }
    printListHelper(head, head);
}

int calculateEvenSumHelper(Node* current, Node* head) {
    if (current == nullptr) return 0;

    int currentValue = (current->data % 2 == 0) ? current->data : 0;

    if (current->next == head) {
        return currentValue;
    }

    return currentValue + calculateEvenSumHelper(current->next, head);
}

int calculateEvenSum(Node* head) {
    if (head == nullptr) return 0;
    return calculateEvenSumHelper(head, head);
}

void clearListHelper(Node* current, Node* head) {
    if (current->next != head) {
        clearListHelper(current->next, head);
    }
    delete current;
}

void clearList(Node*& head) {
    if (head == nullptr) return;

    clearListHelper(head, head);
    head = nullptr; // Після видалення всіх вузлів, обнуляємо голову
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    Node* listHead = nullptr;

    int values[] = { 3, 8, 15, 4, 10, 7 };
    for (int val : values) {
        appendNode(listHead, val);
    }
    cout << "Сформований кiльцевий список: ";
    printList(listHead);
    int sum = calculateEvenSum(listHead);
    cout << "Сума парних елементiв (рекурсивний метод): " << sum << endl;
    clearList(listHead);

    return 0;
}