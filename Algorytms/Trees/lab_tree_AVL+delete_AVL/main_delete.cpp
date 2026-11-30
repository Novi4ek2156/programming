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

void LL_tern(Vertex*& p, bool &ymen) {
    Vertex* q = p->left;
    if (q->balance == 0) {
        q->balance = 1;
        p->balance = 1;
        ymen = false;
    }
    else {
        q->balance = 0;
        p->balance = 0;
    }
    p->left = q->right;
    q->right = p;
    p = q;
}

void RR_tern(Vertex*& p, bool &ymen) {
    Vertex* q = p->right;
    if (q->balance == 0) {
        q->balance = -1;
        p->balance = -1;
        ymen = false;
    }
    else {
        q->balance = 0;
        p->balance = 0;
    }
    p->right = q->left;
    q->left = p;
    p = q;
}

void LR_tern(Vertex*& p) {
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

void RL_tern(Vertex*& p) {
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

void BL(Vertex*& p, bool &ymen) {
    if (p->balance == -1) p->balance = 0;
    else if (p->balance == 0) {
        p->balance = 1;
        ymen = false;
    }
    else if (p->balance == 1) {
        if (p->right->balance >= 0) {
            RR_tern(p, ymen);
        }
        else {
            RL_tern(p);
        }
    }
}

void BR(Vertex*& p, bool &ymen) {
    if (p->balance == 1) p->balance = 0;
    else if (p->balance == 0) {
        p->balance = -1;
        ymen = false;
    }
    else if (p->balance <= -1) {
        if (p->left->balance == 0) {
            LL_tern(p, ymen);
        }
        else LR_tern(p);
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
                    LL_tern(p, rost);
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
                    RR_tern(p, rost);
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

void Del(Vertex*& q,Vertex*& r, bool &ymen) {
    if (r->right != nullptr) {
        Del(q ,r->right, ymen);
        if(ymen == true) BR(r, ymen);
    }
    else {
        q->data = r->data;
        q = r;
        r = r->left;
        ymen = true;
    }
}

void Delete_AVL(int x, Vertex*& p) {
    bool ymen = false;
    if (p == nullptr) {
        cout << "Вершин нету" << endl;
    }
    else if (x < p->data) {
        Delete_AVL(x,p->left);
        if (ymen == true) BL(p, ymen);
    }
    else if (x > p->data) {
        Delete_AVL(x, p->right);
        if (ymen == true) BR(p, ymen);
    }
    else {
        Vertex* q = p;
        if (q->left == nullptr) {
            p = q->right;
            ymen = true;
        }
        else if (q->right == nullptr) {
            p = q->left;
            ymen = true;
        }
        else {
            Del(q ,q->left, ymen);
            if (ymen == true) BL(p, ymen);
        }
        free(q);
    }
}

int main() {
    int mas[10];
    Vertex* root = nullptr;
    for (int i = 0; i < 10; i++) {
        cout << "Введите число: ";
        cin >> mas[i];
    }
    for (int i = 0; i < 10; i++) {
        add_AVL(mas[i], root);
    }
    for (int i =0; i < 10; i++) {
        Obhod_slevo_napravo(root);
        int x;
        cout << endl << "Введите удаляемую вершину: ";
        cin >> x;
        Delete_AVL(x, root);
    }
}