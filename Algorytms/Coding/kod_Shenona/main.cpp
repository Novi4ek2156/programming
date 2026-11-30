#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

void kod_Shenona(vector<double>& P, vector<string>& C, vector<int>& L) {
    int n = P.size() - 1;
    vector<double> Q(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        Q[i] = Q[i - 1] + P[i];
        L[i] = max(1, (int)ceil(-log2(P[i])));
    }

    for (int i = 1; i <= n; i++) {
        double q = Q[i - 1];
        for (int j = 1; j <= L[i]; j++) {
            q *= 2;
            int bit = (int)(q + 1e-12);
            if (bit > 1) bit = 1;
            C[i] += char('0' + bit);
            q -= bit;
        }
    }
}

int main() {
    ifstream file("input.txt", ios::binary);
    if (!file) {
        cout << "Не удалось открыть input.txt\n";
        return 1;
    }

    vector<string> text;
    string s;
    char ch;
    while (file.get(ch)) s += ch;

    for (int i = 0; i < (int)s.size();) {
        unsigned char b = s[i];
        int len = b < 128 ? 1 : (b < 224 ? 2 : (b < 240 ? 3 : 4));
        text.push_back(s.substr(i, len));
        i += len;
    }
    if (text.empty()) return 1;

    map<string, int> count;
    for (string c : text) count[c]++;

    vector<pair<string, int>> a(count.begin(), count.end());
    sort(a.begin(), a.end(), [](auto x, auto y) {
        return x.second > y.second;
    });

    int n = a.size();
    vector<double> P(n + 1, 0);
    vector<int> L(n + 1, 0);
    vector<string> C(n + 1);

    for (int i = 1; i <= n; i++)
        P[i] = (double)a[i - 1].second / text.size();

    kod_Shenona(P, C, L);

    double kraft = 0, H = 0, avg = 0;
    map<string, string> codes;
    double sravn = 0;
    cout << "Код Шеннона\n";
    cout << "Символ | Вероятность символа | Кодовое слово | Длина кодового слова\n";
    cout << string(75, '-') << '\n';
    for (int i = 1; i <= n; i++) {
        string c = a[i - 1].first;
        string name = c == " " ? "пробел" :
                      (c == "\n" ? "\\n" :
                      (c == "\r" ? "\\r" :
                      (c == "\t" ? "\\t" : c)));
        cout << name << " | " << fixed << setprecision(6) << P[i]
             << " | " << C[i] << " | " << L[i] << '\n';
        sravn += P[i];
        kraft += pow(2, -L[i]);
        H -= P[i] * log2(P[i]);
        avg += P[i] * L[i];
        codes[c] = C[i];
    }

    cout << "\nКод Шеннона\n";
    cout << "Неравенство Крафта | Энтропия исходного текста | "
         << "Средняя длина кодового слова | Избыточность кода Шеннона\n";
    cout << string(116, '-') << '\n';
    cout << kraft << (kraft <= 1.0000001 ? " <= 1" : " > 1")
         << " | " << H << " | " << avg << " | " << avg - H << '\n';

    string encoded;
    int bytes = 0;
    int m = min(100, (int)text.size());
    for (int i = 0; i < m; i++) {
        encoded += codes[text[i]];
        bytes += text[i].size();
    }
    //cout << "\nЗакодированная последовательность из " << m << " символов:\n"
    //     << encoded << '\n';
    cout << "Длина закодированной последовательности: " << encoded.size() << " бит\n";
    cout << "Коэффициент сжатия данных: "
         << (encoded.size() / ((double)bytes * 8)) * 100 << '\n';
    cout << "::" << sravn << endl;
}
