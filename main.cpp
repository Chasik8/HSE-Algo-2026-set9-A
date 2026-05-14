#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <chrono>
using namespace std;

typedef vector<string> V;
long long C = 0;
V B;

int gidx(char x) {
    static int m[256] = {0};
    if (m['A'] == 0) {
        string s = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-.";
        for (int i = 0; i < 74; i++) m[(unsigned char)s[i]] = i + 1;
    }
    return m[(unsigned char)x];
}

int scmp(const string &a, const string &b) {
    size_t n = min(a.size(), b.size());
    for (size_t i = 0; i < n; i++) {
        C++;
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return (a.size() < b.size()) ? -1 : (a.size() > b.size() ? 1 : 0);
}

void qs(V &v, int l, int r) {
    if (l >= r) return;
    int i = l, j = r;
    string p = v[(l + r) / 2];
    while (i <= j) {
        while (scmp(v[i], p) < 0) i++;
        while (scmp(v[j], p) > 0) j--;
        if (i <= j) { swap(v[i], v[j]); i++; j--; }
    }
    qs(v, l, j); qs(v, i, r);
}

void ms(V &v, int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    ms(v, l, m); ms(v, m + 1, r);
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        if (scmp(v[i], v[j]) <= 0) B[k++] = v[i++];
        else B[k++] = v[j++];
    }
    while (i <= m) B[k++] = v[i++];
    while (j <= r) B[k++] = v[j++];
    for (int x = l; x <= r; x++) v[x] = B[x];
}

void sqs(V &v, int l, int r, int d) {
    if (l >= r) return;
    swap(v[l], v[(l + r) / 2]);
    char p = (d < (int)v[l].size()) ? v[l][d] : 0;
    int lt = l, gt = r, i = l + 1;
    while (i <= gt) {
        char c = (d < (int)v[i].size()) ? v[i][d] : 0;
        C++;
        if (c < p) swap(v[lt++], v[i++]);
        else if (c > p) swap(v[i], v[gt--]);
        else i++;
    }
    sqs(v, l, lt - 1, d);
    if (p) sqs(v, lt, gt, d + 1);
    sqs(v, gt + 1, r, d);
}

void sms(V &v, int l, int r, int d) {
    if (l >= r) return;
    int m = (l + r) / 2;
    sms(v, l, m, d); sms(v, m + 1, r, d);
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        int c = 0;
        size_t mx = max(v[i].size(), v[j].size());
        for (size_t p = d; p < mx; p++) {
            C++;
            char c1 = (p < v[i].size()) ? v[i][p] : 0;
            char c2 = (p < v[j].size()) ? v[j][p] : 0;
            if (c1 != c2) { c = (c1 < c2) ? -1 : 1; break; }
        }
        if (c <= 0) B[k++] = v[i++];
        else B[k++] = v[j++];
    }
    while (i <= m) B[k++] = v[i++];
    while (j <= r) B[k++] = v[j++];
    for (int x = l; x <= r; x++) v[x] = B[x];
}

void rd(V &v, int l, int r, int d) {
    if (l >= r || d >= 200) return;
    int c[75] = {0};
    for (int i = l; i <= r; i++) c[(d < (int)v[i].size()) ? gidx(v[i][d]) : 0]++;
    int p[75]; p[0] = 0;
    for (int i = 1; i < 75; i++) p[i] = p[i - 1] + c[i - 1];
    V b(r - l + 1);
    for (int i = l; i <= r; i++) {
        int idx = (d < (int)v[i].size()) ? gidx(v[i][d]) : 0;
        b[p[idx]++] = v[i];
    }
    for (int i = 0; i <= r - l; i++) v[l + i] = b[i];
    int s = l;
    for (int i = 1; i < 75; i++) {
        if (c[i] > 1) rd(v, s, s + c[i] - 1, d + 1);
        s += c[i];
    }
}

void rq(V &v, int l, int r, int d) {
    if (r - l + 1 < 74) { sqs(v, l, r, d); return; }
    if (l >= r || d >= 200) return;
    int c[75] = {0};
    for (int i = l; i <= r; i++) c[(d < (int)v[i].size()) ? gidx(v[i][d]) : 0]++;
    int p[75]; p[0] = 0;
    for (int i = 1; i < 75; i++) p[i] = p[i - 1] + c[i - 1];
    V b(r - l + 1);
    for (int i = l; i <= r; i++) {
        int idx = (d < (int)v[i].size()) ? gidx(v[i][d]) : 0;
        b[p[idx]++] = v[i];
    }
    for (int i = 0; i <= r - l; i++) v[l + i] = b[i];
    int s = l;
    for (int i = 1; i < 75; i++) {
        if (c[i] > 1) rq(v, s, s + c[i] - 1, d + 1);
        s += c[i];
    }
}

class StringGenerator {
public:
    static V gen(int n, int t) {
        static V c[3];
        static bool z = false;
        if (!z) {
            mt19937 g(42);
            uniform_int_distribution<> d(10, 200);
            string a = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-.";
            for (int k = 0; k < 3000; k++) {
                int l = d(g); string s(l, ' ');
                for (int i = 0; i < l; i++) s[i] = a[g() % 74];
                c[0].push_back(s);
            }
            c[1] = c[0]; sort(c[1].rbegin(), c[1].rend());
            c[2] = c[0]; sort(c[2].begin(), c[2].end());
            for (int i = 0; i < 150; i++) swap(c[2][g() % 3000], c[2][g() % 3000]);
            z = true;
        }
        return V(c[t].begin(), c[t].begin() + n);
    }
};

class StringSortTester {
    ofstream &out;
public:
    StringSortTester(ofstream &o) : out(o) {}

    void run(V &v, int n, void (*f)(V &, int, int), string nm) {
        C = 0; B.resize(n);
        double t = 0;
        for (int r = 0; r < 5; r++) {
            V b = v;
            auto x = chrono::high_resolution_clock::now();
            f(b, 0, n - 1);
            auto y = chrono::high_resolution_clock::now();
            t += chrono::duration<double, milli>(y - x).count();
        }
        out << "  " << nm << " | " << fixed << setprecision(2) << t / 5 << " мс | " << C / 5 << " ср.\n";
    }

    void run2(V &v, int n, void (*f)(V &, int, int, int), string nm) {
        C = 0; B.resize(n);
        double t = 0;
        for (int r = 0; r < 5; r++) {
            V b = v;
            auto x = chrono::high_resolution_clock::now();
            f(b, 0, n - 1, 0);
            auto y = chrono::high_resolution_clock::now();
            t += chrono::duration<double, milli>(y - x).count();
        }
        out << "  " << nm << " | " << fixed << setprecision(2) << t / 5 << " мс | " << C / 5 << " ср.\n";
    }
};

int main() {
    ofstream f("results.txt");
    if (!f.is_open()) return 1;

    f << "Эмпирический анализ алгоритмов сортировки строк\n";
    f << "ID CodeForces: A1m(374542127), A1q(374542316), A1r(374543132), A1rq(374543320)\n\n";

    StringSortTester tester(f);

    string types[] = {"Случайные", "Обратно отсорт.", "Почти отсорт."};
    
    for (int n = 100; n <= 3000; n += 100) {
        for (int t = 0; t < 3; t++) {
            f << "N=" << n << " (" << types[t] << ")\n";
            V v = StringGenerator::gen(n, t);
            tester.run(v, n, qs, "QUICKSORT");
            tester.run(v, n, ms, "MERGESORT");
            tester.run2(v, n, sqs, "STRING QUICKSORT");
            tester.run2(v, n, sms, "STRING MERGESORT (LCP)");
            tester.run2(v, n, rd, "MSD RADIX SORT");
            tester.run2(v, n, rq, "MSD RADIX + QUICK");
            f << "\n";
        }
    }
    f.close();
    return 0;
}