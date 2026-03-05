#include <bits/stdc++.h>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        for (int i = 1; i <= n; ++i)
            cout << i + i - 1 << ' ';
        cout << '\n';
    }

    #ifndef ONLINE_JUDGE
    while (true);
    #endif
    return 0;
}