// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <functional>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <cassert>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string str;
        cin >> str;
        bool state = 0;
        int ans = 0;
        str += '1';
        rep(i, 0, n - 1) {
            if (str[i] - '0' != state) {
                state ^= 1;
                ans += 1;
            }
        }
        if (ans == 2) {
            ans -= 1;
        } else if (ans >= 3) {
            ans -= 2;
        }
        cout << ans + n << '\n';
    }

    return 0;
}
