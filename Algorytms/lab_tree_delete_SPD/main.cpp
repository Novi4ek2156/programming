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
//переделать
void delete_SDP(int x, Vertex*& root) {
    Vertex** p = &root;

    while(*p != nullptr) {
        if (x < (*p)->data) p = &((*p)->left);
        else if (x > (*p)->data) p = &((*p)->right);
        else break; // данные уже есть в дереве
    }
    if (*p != nullptr) {
        Vertex* q = *p;
        if (q->left == nullptr) *p= q->right;
        else if (q->right == nullptr) *p = q->left;
        else {
            Vertex* r = q->left;
            Vertex* s = q;
            if (r->right == nullptr) {
                r->right = q->right;
                *p = r;
            }
            else {
                while(r->right != nullptr) {
                    s = r;
                    r = r->right;
                }
                s->right = r->left;
                r->left = q->left;
                r->right = q->right;
                *p = r;
            }
        }
    }
}

void Obhod_slevo_napravo(Vertex* root) {
    if (root != nullptr) {
        Obhod_slevo_napravo(root->left);
        cout << root->data << " ";
        Obhod_slevo_napravo(root->right);
    }
}

int main() {
    Vertex* root;
    srand(time(NULL));
    int mas[10];
    fillMassive(mas, 10);
    for (int i =0; i < 10; i++) {
        recursiv_add_SDP(mas[i], root);
    }
    for (int i =0; i < 10; i++) {
        Obhod_slevo_napravo(root);
        int x;
        cout << endl << "Введите x: ";
        cin >> x;
        delete_SDP(x,root);
    }
    Obhod_slevo_napravo(root);
}