#include <iostream>
#define reg register

using namespace std;

constexpr int maxp = 100000;

int poss[maxp + 10], app[maxp + 10];

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
#endif

    reg int n, a[6], pow10[5] = { 1, 10, 100, 1000, 10000 };
    cin >> n;

    reg int cnt = 0, num;
    for (reg int j = 1; j <= n; ++j) {
        num = 0;
        for (reg int i = 1; i <= 5; ++i) {
            cin >> a[i];
            num = num * 10 + a[i];
        }
        for (reg int k = 1; k <= 9; ++k) {
            for (reg int i = 1; i <= 5; ++i) {
                if (a[i] + k <= 9)
                    poss[++cnt] = num + pow10[5 - i] * k;
                else
                    poss[++cnt] = num - pow10[5 - i] * (10 - k);
            }
            for (reg int i = 1; i <= 4; ++i) {
                if (a[i] + k <= 9 && a[i + 1] + k <= 9)
                    poss[++cnt] = num + pow10[5 - i] * k + pow10[5 - i - 1] * k;
                else if (a[i] + k <= 9 && a[i + 1] + k > 9)
                    poss[++cnt] = num + pow10[5 - i] * k - pow10[5 - i - 1] * (10 - k);
                else if (a[i] + k > 9 && a[i + 1] + k <= 9)
                    poss[++cnt] = num - pow10[5 - i] * (10 - k) + pow10[5 - i - 1] * k;
                else
                    poss[++cnt] = num - pow10[5 - i] * (10 - k) - pow10[5 - i - 1] * (10 - k);
            }
        }
    }
    
    reg int ans = 0;
    for (reg int i = 1; i <= cnt; ++i) {
        if (++app[poss[i]] == n)
            ++ans;
    }

    cout << ans;

#ifndef ONLINE_JUDGE
    while (1);
#endif

    return 0;
}