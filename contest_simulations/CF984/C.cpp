#include <bits/stdc++.h>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    int T; cin >> T;
    while (T--) {
        string str; cin >> str;
        str = string(" ") + str;
        int q; cin >> q;
        const int n = str.length() - 1;
        int cnt = 0;
        auto count = [&str, &n](const int i) -> int {
            if (i < 4 || i > n) return 0;
            const string lft = string(1, str[i - 3]) + string(1, str[i - 2]) + string(1, str[i - 1]) + string(1, str[i]);
            return lft == string("1100");
        };
        for (int i = 4; i <= n; ++i)
            if (count(i))
                ++cnt;
        while (q--) {
            int i, v; cin >> i >> v;
            const int orig = count(i) + count(i + 1) + count(i + 2) + count(i + 3);
            str[i] = v + 48;
            const int nw = count(i) + count(i + 1) + count(i + 2) + count(i + 3);
            cnt += nw - orig;
            if (cnt) cout << "YES\n";
            else cout << "NO\n";
        }
    }
    return 0;
}