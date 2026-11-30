#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#define N 10

using namespace std;

int AW[N + 1][N + 1] = {0};
int AP[N + 1][N + 1] = {0};
int AR[N + 1][N + 1] = {0};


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

void createAW(int w[], int n) {
    for (int i = 0; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            AW[i][j] = AW[i][j - 1] + w[j];
        }
    }
}

void createAP_AR(int n) {
    for (int i = 0; i < n; i++) {
        AP[i][i + 1] = AW[i][i + 1];
        AR[i][i + 1] = i + 1;
    }

    for (int h = 2; h <= n; h++) {
        for (int i = 0; i <= n - h; i++) {
            int j = i + h;

            int m = AR[i][j - 1];
            int min = AP[i][m - 1] + AP[m][j];

            for (int k = m + 1; k <= AR[i + 1][j]; k++) {
                int x = AP[i][k - 1] + AP[k][j];

                if (x < min) {
                    m = k;
                    min = x;
                }
            }

            AP[i][j] = min + AW[i][j];
            AR[i][j] = m;
        }
    }
}

void createTree(int L, int R, Vertex*& root, int V[], int w[]) {
    if (L < R) {
        int k = AR[L][R];

        root = new Vertex;
        root->data = V[k];
        root->weight = w[k];
        root->left = nullptr;
        root->right = nullptr;

        createTree(L, k - 1, root->left, V, w);
        createTree(k, R, root->right, V, w);
    }
}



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

void fillMassive2(int a[], int n) {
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
    const int n = 10;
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
    
    int V[N + 1];
    int w[N + 1] = {0};

    for (int i = 1; i <= n; i++) {
        V[i] = mas[i - 1].data;
        w[i] = 1 + rand() % 100;
    }

    Vertex* root = nullptr;

    createAW(w, n);
    createAP_AR(n);
    createTree(0, n, root, V, w);

    cout << fixed << setprecision(3);
    cout << endl << "====================================================================" << endl;
    cout << "|  N  | Дерево | Size |   Sum   | Height | Средневзвеш. высота |" << endl;
    cout << "====================================================================" << endl;
    cout << "| " << n << " |   A1   | " << setw(4) << Size(rootA1) << " | " << setw(7) << Sum(rootA1)
         << " | " << setw(6) << Height(rootA1) << " | " << setw(20) << SrHeight(rootA1) << " |" << endl;
    cout << "| " << n
         << " |  ДОП   | " << setw(4) << Size(root) << " | " << setw(7) << Sum(root) << " | " << setw(6) << Height(root)
         << " | "  << setw(20) << SrHeight(root) << " | " << endl;
    cout << "| " << n << " |   A2   | " << setw(4) << Size(rootA2) << " | " << setw(7) << Sum(rootA2)
         << " | " << setw(6) << Height(rootA2) << " | " << setw(20) << SrHeight(rootA2) << " |" << endl;
    cout << "====================================================================" << endl;

    for (int i =0; i < 11; i++) {
        for (int j = 0; j < 11; j++) {
            cout << AR[i][j] << " ";
        }
        cout << endl;
    }
    Obhod_slevo_napravo(root);


    DeleteTree(rootA1);
    DeleteTree(rootA2);
    return 0;
}
