#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

typedef struct Vertex {
    int data;
    int weight;
    struct Vertex* left;
    struct Vertex* right;
}Vertex;

typedef struct Element {
    int data;
    int weight;
}Element;

void fillMassive(Element a[], int n) {
    for (int i = 0; i < n; i++) {
        bool flag = false;
        int num;

        while (!flag) {
            flag = true;
            num = rand() % 10000;
            for (int j = 0; j < i; j++) {
                if (a[j].data == num) {
                    flag = false;
                    break;
                }
            }
        }
        a[i].data = num;
        a[i].weight = i + 1;
    }
}

void addVertex(int data, int weight, Vertex*& root) {
    if (root == nullptr) {
        root = new Vertex;
        root->data = data;
        root->weight = weight;
        root->left = nullptr;
        root->right = nullptr;
    }
    else if (data < root->data) {
        addVertex(data, weight, root->left);
    }
    else if (data > root->data) {
        addVertex(data, weight, root->right);
    }
}

bool compareA1(const Element& a, const Element& b) {
    return a.weight > b.weight;
}

bool compareA2(const Element& a, const Element& b) {
    return a.data < b.data;
}

void A1(Vertex*& root, int n, Element a[]) {
    sort(a, a + n, compareA1);
    for (int i = 0; i < n; i++) {
        addVertex(a[i].data, a[i].weight, root);
    }
}

void A2(Vertex*& root, int left, int right, Element a[]) {
    if (left > right) {
        return;
    }

    int wes = 0;
    int sum = 0;
    for (int i = left; i <= right; i++) {
        wes += a[i].weight;
    }

    int j = left;
    for (int i = left; i <= right; i++) {
        j = i;
        if (sum < (wes / 2) && (sum + a[i].weight) >= (wes / 2)) {
            break;
        }
        sum += a[i].weight;
    }

    addVertex(a[j].data, a[j].weight, root);
    A2(root, left, j - 1, a);
    A2(root, j + 1, right, a);
}

void Obhod_slevo_napravo(Vertex* root) {
    if (root != nullptr) {
        Obhod_slevo_napravo(root->left);
        cout << root->data << " ";
        Obhod_slevo_napravo(root->right);
    }
}

int Size(Vertex* root) {
    if (root == nullptr) {
        return 0;
    }
    else return 1 + Size(root->left) + Size(root->right);
}

int Height(Vertex* root) {
    if (root == nullptr) {
        return 0;
    }
    else return 1 + max(Height(root->left), Height(root->right));
}

int Sum(Vertex* root) {
    if (root == nullptr) {
        return 0;
    }
    else return root->data + Sum(root->left) + Sum(root->right);
}

int SumLen(Vertex* root, int l) {
    if (root == nullptr) {
        return 0;
    }
    else return l * root->weight + SumLen(root->left, l + 1) + SumLen(root->right, l + 1);
}

int SumWeight(Vertex* root) {
    if (root == nullptr) {
        return 0;
    }
    else return root->weight + SumWeight(root->left) + SumWeight(root->right);
}

double SrHeight(Vertex* root) {
    if (root == nullptr) {
        return 0;
    }
    return (double)SumLen(root, 1) / (double)SumWeight(root);
}

void DeleteTree(Vertex* root) {
    if (root != nullptr) {
        DeleteTree(root->left);
        DeleteTree(root->right);
        delete root;
    }
}

int main() {
    srand(time(nullptr));
    const int n = 100;
    Element mas[n];
    fillMassive(mas, n);

    Vertex* rootA1 = nullptr;
    Vertex* rootA2 = nullptr;

    A1(rootA1, n, mas);
    cout << "Дерево A1:" << endl;
    Obhod_slevo_napravo(rootA1);

    sort(mas, mas + n, compareA2);
    A2(rootA2, 0, n - 1, mas);
    cout << endl << endl << "Дерево A2:" << endl;
    Obhod_slevo_napravo(rootA2);

    cout << fixed << setprecision(2);
    cout << endl << "====================================================================" << endl;
    cout << "|  N  | Дерево | Size |   Sum   | Height | Средневзвеш. высота |" << endl;
    cout << "====================================================================" << endl;
    cout << "| " << n << " |   A1   | " << setw(4) << Size(rootA1) << " | " << setw(7) << Sum(rootA1)
         << " | " << setw(6) << Height(rootA1) << " | " << setw(20) << SrHeight(rootA1) << " |" << endl;
    cout << "| " << n << " |   A2   | " << setw(4) << Size(rootA2) << " | " << setw(7) << Sum(rootA2)
         << " | " << setw(6) << Height(rootA2) << " | " << setw(20) << SrHeight(rootA2) << " |" << endl;
    cout << "====================================================================" << endl;

    DeleteTree(rootA1);
    DeleteTree(rootA2);
    return 0;
}
