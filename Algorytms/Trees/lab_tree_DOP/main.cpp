#include <iostream>
#include <cstdlib>

using namespace std;

const int N = 10;

typedef struct Vertex {
    int data;
    int weight;
    struct Vertex* left;
    struct Vertex* right;
}Vertex;

int AW[N + 1][N + 1] = {0};
int AP[N + 1][N + 1] = {0};
int AR[N + 1][N + 1] = {0};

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

void Sort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i] > a[j]) {
                int temp = a[i];
                a[i] = a[j];
                a[j] = temp;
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
    else {
        return root->data + Sum(root->left) + Sum(root->right);
    }
}

int SumLen(Vertex* root, int l) {
    if (root == nullptr) {
        return 0;
    }
    else {
        return l + SumLen(root->left, l + 1)
                 + SumLen(root->right, l + 1);
    }
}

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

void createTree(int L, int R, Vertex*& root, int V[]) {
    if (L < R) {
        int k = AR[L][R];

        root = new Vertex;
        root->data = V[k];
        root->weight = 0;
        root->left = nullptr;
        root->right = nullptr;

        createTree(L, k - 1, root->left, V);
        createTree(k, R, root->right, V);
    }
}

void DeleteTree(Vertex* root) {
    if (root != nullptr) {
        DeleteTree(root->left);
        DeleteTree(root->right);
        delete root;
    }
}

int main() {
    int n = 100;
    int mas[100];
    int V[N + 1];
    int w[N + 1] = {0};

    fillMassive(mas, n);
    Sort(mas, n);

    for (int i = 1; i <= n; i++) {
        V[i] = mas[i - 1];
        w[i] = 1 + rand() % 100;
    }

    Vertex* root = nullptr;

    createAW(w, n);
    createAP_AR(n);
    createTree(0, n, root, V);

    Obhod_slevo_napravo(root);

    cout << endl;
    cout << "==================================================" << endl;
    cout << "|  N  | Дерево | Size | Sum | Height | Sr.Height |" << endl;
    cout << "==================================================" << endl;

    cout << "| " << n
         << " |  ДОП   | " << Size(root)
         << " | " << Sum(root)
         << " | " << Height(root)
         << " | " << (float)SumLen(root, 1) / Size(root)
         << " |" << endl;

    cout << "==================================================" << endl;

    for (int i =0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            cout << AR[i][j] << " ";
        }
        cout << endl;
     }

    DeleteTree(root);

    return 0;
}