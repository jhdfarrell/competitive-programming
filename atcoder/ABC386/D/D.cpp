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

constexpr int maxn = 1000010, inf = 0x3f3f3f3f;

struct Cell {
    bool white;
    int x, y;
    constexpr bool operator<(const Cell &oth) const {
        return y != oth.y ? y < oth.y : white && !oth.white;
    }
} cells[maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int n, m;
    cin >> n >> m;
    rep(i, 1, m) {
        int x, y;
        cin >> x >> y;
        char c;
        do cin >> c;
        while (c != 'B' && c != 'W');
        cells[i] = { c == 'W', x, y };
    }
    sort(cells + 1, cells + m + 1);

    int mn_white_x = inf;
    rep(i, 1, m) {
        if (cells[i].white) {
            mn_white_x = min(mn_white_x, cells[i].x);
        } else {
            if (mn_white_x <= cells[i].x) {
                cout << "No" << '\n';
                return 0;
            }
        }
    }
    cout << "Yes" << '\n';

    return 0;
}
