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
        int n, x;
        cin >> n >> x;
        rep(i, 0, min(n, x - 1)) {
            cout << i << ' ';
        }
        rep(i, x + 1, n - 1) {
            cout << i << ' ';
        }
        if (x < n)
            cout << x << ' ';
        cout << '\n';
    }

    return 0;
}
