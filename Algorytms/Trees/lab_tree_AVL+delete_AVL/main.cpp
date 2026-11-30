#include <iostream>

using namespace std;

typedef struct Vertex {
    int data;
    int balance;
    struct Vertex* left;
    struct Vertex* right;
}Vertex;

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

void Obhod_slevo_napravo(Vertex* root) {
    if (root != nullptr) {
        Obhod_slevo_napravo(root->left);
        cout << root->data << " ";
        Obhod_slevo_napravo(root->right);
    }
}

void Search(int x, Vertex* root) {
    while (root != nullptr) {
        if (x == root->data) {
            cout << "Найден" << endl;
            break;
        }
        else if (x > root->data){
            root = root->right;            
        }
        else {
            root = root->left;
        }
    }
    if (root == nullptr) {
        cout << "Не найден" << endl;
    }
}

int Size(Vertex* root) {
    if(root == nullptr) {
        return 0;
    }
    else return 1 + Size(root->left) + Size(root->right);
}

int Height(Vertex* root) {
    if (root == nullptr) {
        return 0;
    }
    else {
        return 1 +  max(Height(root->left), Height(root->right));
    }
}

int Sum(Vertex* root) {
    if (root == nullptr) {
        return 0;
    }
    else {
        return root->data + Sum(root->left)+ Sum(root->right);
    }
}

int SumLen(Vertex* root, int l) {
    if (root == nullptr) {
        return 0;
    }
    else {
        return l + SumLen(root->left, l+1) + SumLen(root->right, l+1);
    }
}

void LL_tern(Vertex* p) {
    Vertex* q = p->left;
    p->balance = 0;
    q->balance = 0;
    p->left = q->right;
    q->right = p;
    p = q;
}

void RR_tern(Vertex* p) {
    Vertex* q = p->right;
    p->balance = 0;
    q->balance = 0;
    p->right = q->left;
    q->left = p;
    p = q;
}

void LR_tern(Vertex* p) {
    Vertex* q = p->left;
    Vertex* r = q->right;
    if (r->balance  < 0) p->balance = 1;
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

void RL_tern(Vertex* p) {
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

Vertex* ISDP(int a[],int left, int right) {
    if (left > right) {
        return nullptr;
    }
    else {
        int m = (left + right) / 2;
        Vertex* p = new Vertex;
        p->data = a[m];
        p->left = ISDP(a, left, m - 1);
        p->right = ISDP(a,m+1, right);
        return p;
    }
}

void add_AVL(int data, Vertex*& p) {
    bool rost = false;
    if (p == nullptr) {
        p = new Vertex;
        p->data = data;
        p->left = nullptr;
        p->right = nullptr;
        p->balance = 0;
        rost = true;
    }
    else if (p->data > data) {
        add_AVL(data,p->left);
        if (rost == true) {
            if (p->balance > 0) {
                p->balance = 0;
                rost = false;
            }
            else if (p->balance == 0) {
                p->balance = -1;
                rost = true;
            }
            else {
                if (p->left->balance < 0) {
                    LL_tern(p);
                    rost = false;
                }
                else {
                    LR_tern(p);
                    rost = false;
                }
            }
        }
    }
    else if (p->data < data) {
        add_AVL(data, p->right);
        if (rost == true) {
            if (p->balance < 0) {
                p->balance = 0;
                rost = false;
            }
            else if (p->balance > 0) {
                p->balance = 1;
                rost = true;
            }
            else {
                if (p->right->balance > 0) {
                    RR_tern(p);
                    rost = false;
                }
                else {
                    RL_tern(p);
                    rost = false;
                }
            }
        }
    }
    else {
        return;
    }
}

int main() {
    int mas[100];
    fillMassive(mas, 100);
    Vertex* root = nullptr;
    Vertex* root1 = nullptr;
    for (int i = 0; i < 100; i++) {
        add_AVL(mas[i], root);
    }
    root1 = ISDP(mas,0, 100-1);
    Obhod_slevo_napravo(root);
    cout << endl << "==================================================" << endl;
    cout << "|  N  | Дерево  |  Size  |  Sum  | Height | Sr.Height |" << endl;
    cout << "==================================================" << endl;
    cout << "| 100 |  AVL  | " << Size(root) << "    | " << Sum(root) << "  | " << Height(root) << "      | " << (float)SumLen(root, 1) / (float)Size(root) << "       |" << endl;
    cout << "| 100" << " |  ИСДП | " << Size(root1) << "    | " << Sum(root1) << "  | " << Height(root1) << "      | " << (float)SumLen(root1, 1) / (float)Size(root1) << "       |" << endl;
}