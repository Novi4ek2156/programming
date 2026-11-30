#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cmath>
#include <algorithm>
#include <locale>
using namespace std;

#define MAX 1024

bool Load(wchar_t Symbol[], int Count[], double P[], int &n, int &bytes) {
    wifstream file("text.txt");
    if (!file) return false;

    wstring text;
    wchar_t ch;
    while (file.get(ch)) text += ch;

    int total = text.size();
    for (wchar_t s : text) {
        if (s <= 127) bytes++;
        else bytes += 2;

        int j = 0;
        while (j < n && Symbol[j] != s) j++;
        if (j == n) {
            if (n == MAX) return false;
            Symbol[n++] = s;
        }
        Count[j]++;
    }

    for (int i = 0; i < n; i++)
        P[i] = double(Count[i]) / total;

    int order[MAX];
    for (int i = 0; i < n; i++) order[i] = i;
    stable_sort(order, order + n, [&](int a, int b) {
        return P[a] > P[b];
    });

    wchar_t S[MAX];
    int F[MAX];
    for (int i = 0; i < n; i++) {
        S[i] = Symbol[order[i]];
        F[i] = Count[order[i]];
    }
    for (int i = 0; i < n; i++) {
        Symbol[i] = S[i];
        Count[i] = F[i];
        P[i] = double(F[i]) / total;
    }
    return true;
}

int Med(const double P[], int L, int R) {
    double SL = 0, SR = P[R];
    for (int i = L; i < R; i++) SL += P[i];
    int m = R;
    while (SL >= SR && m > L + 1) {
        m--;
        SL -= P[m];
        SR += P[m];
    }
    if (m < R && abs(SL + P[m] - (SR - P[m])) < abs(SL - SR))
        return m;
    return m - 1;
}

int MedA2(const double P[], int L, int R) {
    double SL = 0, SR = 0;
    for (int i = L; i <= R; i++) SR += P[i];
    for (int m = L; m < R; m++) {
        SL += P[m];
        SR -= P[m];
        if (SL >= SR) return m;
    }
    return R - 1;
}

void Fano(const double P[], string C[], int Length[], int L, int R, int k, bool A2) {
    if (L < R) {
        k++;
        int m = A2 ? MedA2(P, L, R) : Med(P, L, R);
        for (int i = L; i <= R; i++) {
            C[i] += (i <= m) ? '0' : '1';
            Length[i]++;
        }
        Fano(P, C, Length, L, m, k, A2);
        Fano(P, C, Length, m + 1, R, k, A2);
    }
}

void Print(const wchar_t Symbol[], const int Count[], const double P[], const string C[], const int Length[], int n) {
    double K = 0, H = 0, L = 0;
    long long bits = 0;
    wcout << L"Символ | Вероятность символа | Кодовое слово | Длина\n";
    for (int i = 0; i < n; i++) {
        wstring s(1, Symbol[i]);
        if (s == L" ") s = L"' '";
        if (s == L"\n") s = L"\\n";
        if (s == L"\r") s = L"\\r";
        if (s == L"\t") s = L"\\t";
        wcout << left << fixed << setprecision(6)
             << setw(8) << s << L" | " << setw(19) << P[i]
             << L" | " << setw(14) << wstring(C[i].begin(), C[i].end()) << L" | " << Length[i] << '\n';
        K += pow(2.0, -Length[i]);
        H -= P[i] * log2(P[i]);
        L += P[i] * Length[i];
        bits += 1LL * Count[i] * Length[i];
    }
    wcout << L"\nНеравенство Крафта | Энтропия текста | Средняя длина | Избыточность\n"
         << setw(18) << K << L" | " << setw(15) << H << L" | "
         << setw(13) << L << L" | " << 1 - H / L << '\n';
    wcout << L"Крафт: " << K << " " << (K <= 1 + 1e-10 ? L"выполнено" : L"не выполнено") << '\n';
    wcout << L"Средняя длина >= энтропии: " << (L + 1e-10 >= H ? L"да" : L"нет") << '\n';
    wcout << L"Длина закодированного текста: " << bits << L" бит\n";
    wcout << L"Абсолютная избыточность: " << L - H << '\n';
}

int main() {
    locale::global(locale(""));
    wcout.imbue(locale());
    wchar_t Symbol[MAX];
    string C[MAX];
    int Count[MAX] = {}, Length[MAX] = {};
    double P[MAX] = {};
    int n = 0, bytes = 0;

    if (!Load(Symbol, Count, P, n, bytes)) {
        wcout << L"Ошибка открытия файла или переполнение массива\n";
        return 1;
    }
    if (n == 0) return 0;
    int bits = bytes * 8;
    wcout << L"Расчетный размер: " << bytes << L" байт, " << bits << L" бит\n";

    for (int a = 0; a < 2; a++) {
        for (int i = 0; i < n; i++) {
            C[i].clear();
            Length[i] = 0;
        }
        if (n == 1) { C[0] = "0"; Length[0] = 1; }
        else Fano(P, C, Length, 0, n - 1, 0, a == 1);
        wcout << (a == 0 ? L"\nКод Фано\n" : L"\nКод Фано (А2)\n");
        Print(Symbol, Count, P, C, Length, n);
    }
}
