#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

typedef struct Vertex {
    int data;
    int balance;
    Vertex* left;
    Vertex* right;
} Vertex;

int VR = 1, HR = 1;
bool rost = false;

void fillMassive(int a[], int n) {
    for (int i = 0; i < n; i++) {
        bool flag = false;
        int num;

        while (!flag) {
            flag = true;
            num = i + rand() % 100;

            for (int j = 0; j < i; j++) {
                if (a[j] == num) {
                    flag = false;
                    break;
                }
            }
        }
        a[i] = num;
    }
}

void Obhod_slevo_napravo(Vertex* p) {
    if (p != nullptr) {
        Obhod_slevo_napravo(p->left);
        cout << p->data << " ";
        Obhod_slevo_napravo(p->right);
    }
}

int Size(Vertex* p) {
    if (p == nullptr) return 0;
    return 1 + Size(p->left) + Size(p->right);
}

int Sum(Vertex* p) {
    if (p == nullptr) return 0;
    return p->data + Sum(p->left) + Sum(p->right);
}

int Height(Vertex* p) {
    if (p == nullptr) return 0;
    return 1 + max(Height(p->left), Height(p->right));
}

int SumLen(Vertex* p, int l) {
    if (p == nullptr) return 0;
    return l + SumLen(p->left, l + 1)
             + SumLen(p->right, l + 1);
}

void LL_turn(Vertex*& p) {
    Vertex* q = p->left;
    p->balance = 0;
    q->balance = 0;
    p->left = q->right;
    q->right = p;
    p = q;
}

void RR_turn(Vertex*& p) {
    Vertex* q = p->right;
    p->balance = 0;
    q->balance = 0;
    p->right = q->left;
    q->left = p;
    p = q;
}

void LR_turn(Vertex*& p) {
    Vertex* q = p->left;
    Vertex* r = q->right;

    if (r->balance < 0) p->balance = 1;
    else p->balance = 0;

    if (r->balance > 0) q->balance = -1;
    else q->balance = 0;

    r->balance = 0;
    q->right = r->left;
    p->left = r->right;
    r->left = q;
    r->right = p;
    p = r;
}

void RL_turn(Vertex*& p) {
    Vertex* q = p->right;
    Vertex* r = q->left;

    if (r->balance > 0) p->balance = -1;
    else p->balance = 0;

    if (r->balance < 0) q->balance = 1;
    else q->balance = 0;

    r->balance = 0;
    q->left = r->right;
    p->right = r->left;
    r->left = p;
    r->right = q;
    p = r;
}

void add_AVL(int data, Vertex*& p) {
    if (p == nullptr) {
        p = new Vertex{data, 0, nullptr, nullptr};
        rost = true;
    }
    else if (data < p->data) {
        add_AVL(data, p->left);

        if (rost) {
            if (p->balance > 0) {
                p->balance = 0;
                rost = false;
            }
            else if (p->balance == 0) {
                p->balance = -1;
            }
            else {
                if (p->left->balance < 0)
                    LL_turn(p);
                else
                    LR_turn(p);
                rost = false;
            }
        }
    }
    else if (data > p->data) {
        add_AVL(data, p->right);

        if (rost) {
            if (p->balance < 0) {
                p->balance = 0;
                rost = false;
            }
            else if (p->balance == 0) {
                p->balance = 1;
            }
            else {
                if (p->right->balance > 0)
                    RR_turn(p);
                else
                    RL_turn(p);
                rost = false;
            }
        }
    }
}

void add_DBD(int data, Vertex*& p) {
    if (p == nullptr) {
        p = new Vertex{data, 0, nullptr, nullptr};
        VR = 1;
    }
    else if (data < p->data) {
        add_DBD(data, p->left);

        if (VR == 1) {
            if (p->balance == 0) {
                Vertex* q = p->left;
                p->left = q->right;
                q->right = p;
                p = q;
                q->balance = 1;
                VR = 0;
                HR = 1;
            }
            else {
                p->balance = 0;
                VR = 1;
                HR = 0;
            }
        }
        else {
            HR = 0;
        }
    }
    else if (data > p->data) {
        add_DBD(data, p->right);

        if (VR == 1) {
            p->balance = 1;
            HR = 1;
            VR = 0;
        }
        else if (HR == 1) {
            if (p->balance == 1) {
                Vertex* q = p->right;
                p->balance = 0;
                q->balance = 0;
                p->right = q->left;
                q->left = p;
                p = q;
                VR = 1;
                HR = 0;
            }
            else {
                HR = 0;
            }
        }
    }
}

void DeleteTree(Vertex* p) {
    if (p != nullptr) {
        DeleteTree(p->left);
        DeleteTree(p->right);
        delete p;
    }
}

int main() {
    srand(time(0));

    int mas[100];
    fillMassive(mas, 100);

    Vertex* rootAVL = nullptr;
    Vertex* rootDBD = nullptr;

    for (int i = 0; i < 100; i++) {
        add_AVL(mas[i], rootAVL);

        VR = 1;
        HR = 1;
        add_DBD(mas[i], rootDBD);
    }

    cout << "Obhod DBD:" << endl;
    Obhod_slevo_napravo(rootDBD);

    cout << endl << endl;
    cout << "N = 100" << endl;
    cout << "Tree  Size  Sum  Height  Sr.Height" << endl;

    cout << "AVL   "
         << Size(rootAVL) << "  "
         << Sum(rootAVL) << "  "
         << Height(rootAVL) << "  "
         << (float)SumLen(rootAVL, 1) / Size(rootAVL)
         << endl;

    cout << "DBD   "
         << Size(rootDBD) << "  "
         << Sum(rootDBD) << "  "
         << Height(rootDBD) << "  "
         << (float)SumLen(rootDBD, 1) / Size(rootDBD)
         << endl;

    DeleteTree(rootAVL);
    DeleteTree(rootDBD);

    return 0;
}
