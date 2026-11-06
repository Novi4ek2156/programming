#include <iostream> // B-2 C-1 S-3 D-4 E-3
#include <string>
#include <fstream> // ./merge | iconv -f CP866 -t UTF-8
#include <cstring>

using namespace std;

struct FileEmployee {
    char fio[30];
    short int tabNumber;
    char position[22];
    char birthDate[10]; 
};

struct Node {
    Node* next;
    FileEmployee data;
};

struct Queue {
    Node* head;
    Node* tail;
};

void initQueue(Queue* q) {
    q->head = nullptr;
    q->tail = nullptr;
}

void pushQueue(Queue* q, FileEmployee data) {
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

int fillQueueFromBinary(Queue* q) {
    ifstream file("/Users/novi4ek/projects/testBase2.dat", ios::binary);
    if (!file.is_open()) {
        cout << "Не удалось открыть файл!" << endl;
        return 0;
    }

    initQueue(q);
    FileEmployee rawData;
    int validRecords = 0;

    while (file.read(reinterpret_cast<char*>(&rawData), sizeof(FileEmployee))) {
        pushQueue(q, rawData);
        validRecords++;
    }

    file.close();
    cout << "\x93\xE1\xAF\xA5\xE8\xAD\xAE\x20\xAF\xE0\xAE\xE7\xA8\xE2\xA0\xAD\xAE\x20\xA7\xA0\xAF\xA8\xE1\xA5\xA9\x3A\x20" << validRecords << endl;
    return validRecords;
}

int getSize(Queue* q) {
    int count = 0;
    Node* p = q->head;
    while (p != nullptr) {
        count++;
        p = p->next;
    }
    return count;
}

void printQueue(Queue* q, int limit) {
    Node* current = q->head;
    int i = 0;
    cout << "\xAD\xAE\xAC\xA5\xE0             \x94\x88\x8E         \x92\xA0\xA1\x2E\x20\xAD\xAE\xAC\xA5\xE0         \x84\xAE\xAB\xA6\xAD\xAE\xE1\xE2\xEC      \x84\xA0\xE2\xA0\x20\xE0\xAE\xA6\xAB\xA5\xAD\xA8\xEF  " << endl;
    while (current != nullptr && i <= limit) {
        cout << i << "      ";
        cout << current->data.fio << "   ";
        cout << current->data.tabNumber << "    ";
        cout << current->data.position << "      ";
        cout << current->data.birthDate << "\n";
        i++;
        current = current->next;
    }
}

bool isEmpty(Queue* q) {
    return q->head == nullptr;
}

FileEmployee dequeue(Queue* q) {
    if (isEmpty(q)) {
        return FileEmployee{};
    }
    Node* temp = q->head;
    FileEmployee data = temp->data;
    q->head = q->head->next;
    if (q->head == nullptr) {
        q->tail = nullptr;
    }
    delete temp;
    return data;
}

void Split(Queue* S, Node*& a, Node*& b, int& n) {
    Node* k;
    Node* p;
    a = S->head;
    b = S->head->next;
    n = 1;
    k = a;
    p = b;
    while (p != nullptr) {
        n = n + 1;
        k->next = p->next;
        k = p;
        p = p->next;
    }
    if (k != nullptr) k->next = nullptr;
}

void moveNode(Node*& src, Queue* dst) {
    Node* t = src;
    src = src->next;
    t->next = nullptr;
    if (dst->head == nullptr) {
        dst->head = t;
    }
    else {
        dst->tail->next = t;
    }
    dst->tail = t;
}

bool lessOrEqual(Node* x, Node* y) {
    if (x->data.tabNumber != y->data.tabNumber)
        return x->data.tabNumber < y->data.tabNumber;
    return strncmp(x->data.fio, y->data.fio, sizeof(x->data.fio)) <= 0;
}
 
void Merge(Node*& a, int q, Node*& b, int r, Queue* c) {
    while (q != 0 && r != 0) {
        if (lessOrEqual(a, b)) {
            moveNode(a, c);
            q = q - 1;
        } else {
            moveNode(b, c);
            r = r - 1;
        }
    }
    while (q > 0) {
        q = q - 1;
        moveNode(a, c);
    }
    while (r > 0) {
        r = r - 1;
        moveNode(b, c);
    }
}
 
void Merge_sort(Queue* S) {
    if (S->head == nullptr || S->head->next == nullptr) {
        return;
    }

    Node* a;    
    Node* b;    
    Queue c[2];   
    int n;        // количество элементов в S
    int p;        // предполагаемый размер серии
    int q;        // фактический размер серии в списке a
    int r;        // фактический размер серии в списке b
    int m;        // текущее количество элементов в списках a и b
    int i;        // номер активной очереди
 
    Split(S, a, b, n);
    p = 1;
    while (p < n) {
        initQueue(&c[0]);
        initQueue(&c[1]);
        i = 0;
        m = n;
        while (m > 0) {
            if (m >= p) q = p; else q = m;
            m = m - q;
            if (m >= p) r = p; else r = m;
            m = m - r;
            Merge(a, q, b, r, &c[i]);
            i = 1 - i;
        }
        if (c[0].tail) c[0].tail->next = nullptr;
        if (c[1].tail) c[1].tail->next = nullptr;
        a = c[0].head;
        b = c[1].head;
        p = 2 * p;
    }
    c[0].tail->next = nullptr;
    S->head = c[0].head;
    S->tail = c[0].tail;
}

Node* buildIndex(Queue* q, int& size) {
    size = getSize(q);
    if (size == 0) return nullptr;

    Node* idx = new Node[size];
    Node* p = q->head;
    for (int i = 0; i < size; i++) {
        idx[i].data.tabNumber = p->data.tabNumber;
        idx[i].next = p;
        p = p->next;
    }
    return idx;
}

int binarySearch(Node* idx, int size, short int key) {
    if (size == 0) return -1; 
    int L = 0, R = size - 1;
    while (L < R) {
        int m = (L + R) / 2;
        if (idx[m].data.tabNumber < key) L = m + 1;
        else R = m;
    }
    if (idx[R].data.tabNumber == key) return R;   
    return -1;                     
}

void printFound(Node* idx, int size, short int key) {
    int pos = binarySearch(idx, size, key);
    if (pos == -1) {
        cout << "Not found" << endl;
        return;
    }
    while (pos <= size && idx[pos].data.tabNumber == key) {
        FileEmployee& e = idx[pos].next->data;
        cout << pos << "      " << e.fio << "   " << e.tabNumber << "    "
             << e.position << "      " << e.birthDate << endl;
        pos++;
    }
}

void clearQueue(Queue* q) {
    while (!isEmpty(q)) {
        dequeue(q);
    }
}

int main() {
    Queue employeeQueue;
    initQueue(&employeeQueue);
    string cmd;
    int count = fillQueueFromBinary(&employeeQueue);
    if (count == 0) {
        cout << "\x8D\xA5\xE2\x20\xA4\xA0\xAD\xAD\xEB\xE5\x20\xA4\xAB\xEF\x20\xE1\xAE\xE0\xE2\xA8\xE0\xAE\xA2\xAA\xA8" << endl;
        return 1;
    }

    cout << "\x8A\xAE\xAC\xA0\xAD\xA4\xEB\x3A\n"
        << "\x82\xEB\xAF\xAE\xAB\xAD\xA8\xE2\xEC\x20\xE1\xAE\xE0\xE2\xA8\xE0\xAE\xA2\xAA\xE3\x20\x2D\x20\x73\x6F\x72\x74\n"
        << "\x82\xEB\xA2\xA5\xE1\xE2\xA8\x20\xA2\xE1\xEE\x20\xA1\xA0\xA7\xE3\x20\x2D\x20\x76\x69\x65\x77\x5F\x61\x6C\x6C\n"
        << "\x82\xEB\xA2\xA5\xE1\xE2\xA8\x20\xE7\xA0\xE1\xE2\xEC\x20\xA7\xA0\xAF\xA8\xE1\xA5\xA9\x20\xA8\xA7\x20\xA1\xA0\xA7\xEB\x20\x2D\x20\x76\x69\x65\x77\x5F\x73\x74\x72\n"
        << "\x81\xA8\xAD\xA0\xE0\xAD\xEB\xA9\x20\xAF\xAE\xA8\xE1\xAA\x20\x2D\x20\x62\x69\x6E\x5F\x73\x65\x61\x72\x63\x68\x20\n"
        << "\x82\xEB\xA9\xE2\xA8\x20\x2D\x20\x65\x78\x69\x74"
        <<endl;
    while (true) {
        cout << ">";
        cin >> cmd;
        if (cmd == "exit") {
            clearQueue(&employeeQueue);
            break;
        }
        else if (cmd == "sort") {
            Merge_sort(&employeeQueue);
        }
        else if (cmd == "view_all") {
            printQueue(&employeeQueue, 4000);
        }
        else if (cmd == "view_str") {
            string look;
            cout << "\x82\xEB\x20\xA2\xAE\xE8\xAB\xA8\x20\xA2\x20\xE0\xA5\xA6\xA8\xAC\x20\xE1\xE2\xE0\xA0\xAD\xA8\xE7\xAD\xAE\xA3\xAE\x20\xAF\xE0\xAE\xE1\xAC\xAE\xE2\xE0\xA0\x20\xA2\xA2\xA5\xA4\xA8\xE2\xA5\x20\x3C\xE7\xA8\xE1\xAB\xAE\x20\xA7\xA0\xAF\xA8\xE1\xA5\xA9\x20\xA4\xAB\xEF\x20\xAF\xE0\xAE\xE1\xAC\xAE\xE2\xE0\xA0\x3E\x20\xE7\xE2\xAE\xA1\xEB\x20\xAF\xAE\xE1\xAC\xAE\xE2\xE0\xA5\xE2\xEC\x20\xA7\xA0\xAF\xA8\xE1\xA8\x20\xA8\xAB\xA8\x20\x71\x20\xE7\xE2\xAE\xA1\xEB\x20\xA2\xEB\xA9\xE2\xA8\x20\xA8\xA7\x20\xE0\xA5\xA6\xA8\xAC\xA0\x20\xAF\xE0\xAE\xE1\xAC\xAE\xE2\xE0\xA0\n";
            int n = 0;
            while (true) {
                cout << ">>";
                cin >> look;
                if (look == "q") {
                    break;
                }
                else {
                    int n = stoi(look);
                    printQueue(&employeeQueue, n);
                }
            }
        }
        else if (cmd == "binary_search") {
            int idxSize = 0;
            Node* index = buildIndex(&employeeQueue,idxSize);
            short int key;
            cin >> key;
            printFound(index, idxSize, key);
        }
    }
    return 0;
}
