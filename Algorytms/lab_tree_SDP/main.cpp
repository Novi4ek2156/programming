#include <iostream>
#include <ctime>

using namespace std;

typedef struct Vertex{
    int data;
    struct Vertex* left;
    struct Vertex* right;
}Vertex;

void fillMassive(int a[], int n) {
    for (int i = 0; i < n; i++) {
        bool flag = false;
        int num;
        
        while (!flag) {
            flag = true;
            num = i + rand() % 10000;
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


void add_SDP(int data, Vertex*& root) { 
    Vertex** p = &root;
    while(*p != nullptr) {
        if (data < (*p)->data) p = &((*p)->left);
        else if (data > (*p)->data) p = &((*p)->right);
        else {
            cout << "Данные уже есть" << endl;
            break;
        }
    }
    if (*p == nullptr) {
        *p = new Vertex;
        (*p)->data = data;
        (*p)->left = nullptr;
        (*p)->right = nullptr;
    }
}

void delete_SDP(int x, Vertex*& root) {
    Vertex** p = &root;

    while(*p != nullptr) {
        if ((*p)->data < x) p = &((*p)->right);
        else if ((*p)->data > x) p = &((*p)->left);
        else break;
    }
    if (*p != nullptr) {
        Vertex* q = *p;
        if (q->left == nullptr) {
            *p = q->right;
        } 
        else if (q->right == nullptr) {
            *p = q->left;
        }
        else { 
            Vertex* r = q->left;
            Vertex* s = q;
            while(r->right != nullptr) {
                s = r;
                r = r->right;
            }
        
            if (s == q) s->right = r->left;
            else s->right = r->right;
            r->left = q->left;
            r->right = q->right;
            *p = r;
        }
        delete(q);
    } 
    else {
        cout << "Элемент с ключом " << x << " не найден" << endl;
    }
}

void Obhod_slevo_napravo(Vertex* root) {
    if (root != nullptr) {
        Obhod_slevo_napravo(root->left);
        cout << root->data << " ";
        Obhod_slevo_napravo(root->right);
    }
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

void Search(int x, Vertex* root) {
    while (root != nullptr) {
        if (x == root->data) {
            cout << "Найден" << endl;
        }
        else if (x > root->data){
            root = root->right;            
        }
        else {
            root = root->left;
        }
    }
}

void recursiv_add_SDP(int data, Vertex*& root) {
    if (root == nullptr) {
        root = new Vertex;
        root->data = data;
        root->left = nullptr;
        root->right = nullptr;
    }
    else if (data < root->data) {
        recursiv_add_SDP(data, root->left);
    }
    else if (data > root->data) {
        recursiv_add_SDP(data, root->right);
    }
    else {
        cout << "Вершина " << data << " уже есть в дереве" << endl;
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

int main() {
    cout << "==================================================" << endl;
    cout << "|  N  | Дерево  |  Size  |  Sum  | Height | Sr.Height |" << endl;
    cout << "==================================================" << endl;

    int sizes[] = {100, 200, 300, 400, 500};
    for (int n : sizes) {
        int* mas = new int[n];
        fillMassive(mas, n);
        Vertex* root = nullptr;
        Vertex* root1 = nullptr;
        Vertex* root2 = nullptr;
        root = ISDP(mas, 0, n - 1);
        for (int i = 0; i < n; i++) {
            add_SDP(mas[i], root1);
        } 
        for (int i = 0; i < n; i++) {
            recursiv_add_SDP(mas[i], root2);
        }
        
        cout << "| " << n << " |  ИСДП   | " << Size(root) << "    | " << Sum(root) << "  | " << Height(root) << "      | " << (float)SumLen(root, 1) / (float)Size(root) << "       |" << endl;
        cout << "|     |  СДП    | " << Size(root1) << "    | " << Sum(root1) << "  | " << Height(root1) << "      | " << (float)SumLen(root1, 1) / (float)Size(root1) << "       |" << endl;
        cout << "|     | СДП рек | " << Size(root2) << "    | " << Sum(root2) << "  | " << Height(root2) << "      | " << (float)SumLen(root2, 1) / (float)Size(root2) << "       |" << endl;
        cout << "--------------------------------------------------" << endl;
        delete[] mas;
    }
    //cout << "Дерево до удаления вершины" << endl;
    //Obhod_slevo_napravo(root1);
    // для удаления 10 вершин
 //   for(int i =0; i < 10; i++) {
 //       int x = 0;
 //       cout << "Введите х: ";
 //       cin >> x;
 //       delete_SDP(x, root1);
 //       Obhod_slevo_napravo(root1);
 //   }
}