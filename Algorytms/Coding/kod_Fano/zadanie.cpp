#include <iostream>

using namespace std;

typedef struct Node {
    int data;
    struct Node* next;
}Node;

typedef struct Queue {
    Node* head;
    Node* tail;
} Queue;

void pushQueue(Queue* q, int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->next = nullptr;

    if (q->head == nullptr) {
        q->head = newNode;
        q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

void printQueue(Queue* q) {
    Node* n = (*q).head;
    while (n != nullptr) {
        cout << n->data << " ";
        n = n->next;
    }
    cout << endl;
}

bool isEmpty(Queue* q) {
    return q->head == nullptr;
}

void removeSecond(Queue* q) {
    if (isEmpty(q)) return;
    Node* first = q->head;
    Node* second = first->next;
    first->next = second->next;
    if (q->tail == second) {
        q->tail = first;
    }

    delete second;
}

void swapFirstAndFifth(Queue* q) {
    if (isEmpty(q)) return;

    Node* first = q->head;
    Node* prevFifth = q->head;

    for (int i = 1; i < 4; i++) {
        prevFifth = prevFifth->next;
    }

    Node* fifth = prevFifth->next;
    if (fifth == nullptr) return; 

    Node* second = first->next;
    Node* sixth = fifth->next;

    q->head = fifth;         
    fifth->next = second;     
    prevFifth->next = first;  
    first->next = sixth;      

    if (q->tail == fifth) {
        q->tail = first;
    }
}

int main() {
    Queue q = {};
    int data[10];
    for (int i = 0; i < 10; i++) {
        cin >> data[i];
    }
    for (int i =0; i < 10; i++) {
        pushQueue(&q, data[i]);
    }
    printQueue(&q);
    swapFirstAndFifth(&q);
    cout << "Меняем местами 1-й и 5-й: ";
    printQueue(&q);
    removeSecond(&q);
    cout << "Удаление второго: ";
    printQueue(&q);
}