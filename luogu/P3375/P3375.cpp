#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

const int maxn = 1000007;

int pe[maxn], ln_ans1, ans1[maxn];

string a, b;

inline void kmpFind() {
    pe[0] = 0;
    for (int i = 1, m = 0; i < b.length(); i++) {
        while (m && b[m] != b[i])
            m = pe[m - 1];
        m += (b[m] == b[i]);
        pe[i] = m;
    }
    for (int i = 0, m = 0; i < a.length(); i++) {
        while (m && a[i] != b[m])
            m = pe[m - 1];
        m += (a[i] == b[m]);
        if (m == b.length()) {
            ans1[++ln_ans1] = i - m + 2;
            m = pe[m - 1];
        }
    }
}

int main() {
    cin >> a >> b;

    kmpFind();

    for (int i = 1; i <= ln_ans1; i++)
        printf("%d\n", ans1[i]);
    for (int i = 0; i < b.length(); i++)
        printf("%d ", pe[i]);

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}