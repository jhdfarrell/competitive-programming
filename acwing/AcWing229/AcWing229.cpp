#include <iostream>
#ifndef ONLINE_JUDGE
#define DEBUG
#endif

using namespace std;

constexpr int maxn = 110;

int a[maxn], org[maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    #endif
    
    int n;
    
    cin >> n;

    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        cin >> a[i], ans += (org[i] = a[i]);

    int row = 1;
    for (int k = 30; ~k; --k) {
        for (int i = row; i <= n; ++i)
            if (a[i] >> k & 1 && (org[i] > org[row] || !(a[row] >> k & 1))) {
                swap(a[i], a[row]);
                swap(org[i], org[row]);
            }
        if (a[row] >> k & 1) {
            ans -= org[row];
            for (int i = row + 1; i <= n; ++i)
                if (a[i] >> k & 1)
                    a[i] ^= a[row];
            ++row;
        }
    }

    cout << ans;

    #ifndef ONLINE_JUDGE
    while (true);
    #endif

    return 0;
}