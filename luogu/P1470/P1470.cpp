#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

const int maxn = 200007, maxm = 207;

bool dp[maxn + maxm];
int ln;
string tmp, a[maxm], b;

int main() {
    for (ln = 1; 1; ln++) {
        cin >> a[ln];
        if (a[ln] == ".")
            break;
    }
    ln--;

    while (cin >> tmp)
        b += tmp;

    for (int i = 1; i <= ln; i++) {
        if (b.substr(0, a[i].length()) == a[i])
            dp[a[i].length() - 1] = 1;
    }

    int ans = 0;
    for (int i = 0; i < b.length(); i++) {
        if (!dp[i])
            continue;
        ans = i + 1;
        for (int j = 1; j <= ln; j++) {
            if (i + a[j].length() >= b.length())
                continue;
            if (b.substr(i + 1, a[j].length()) == a[j])
                dp[i + a[j].length()] = 1;
        }
    }

    cout << ans;

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}