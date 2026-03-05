#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

const int maxn = 1000007;

int n, knext[maxn];
string str;

int main() {
    cin >> n >> str;

    knext[0] = 0;
    for (int i = 1, m = 0; i < n; i++) {
        while (m && str[m] != str[i])
            m = knext[m - 1];
        m += (str[m] == str[i]);
        knext[i] = m;
    }

    cout << n - knext[n - 1];

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}