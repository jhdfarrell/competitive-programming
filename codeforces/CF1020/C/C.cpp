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

pair<int, ll> solve(const int l, const int r, const int k) {
    if (r - l + 1 < k) return { 0, 0LL };
    if (l == r) return { 1, l };
    const int mid = l + r >> 1;
    if (r - l + 1 & 1) {
        const auto p = solve(l, mid - 1, k);
        return { p.first * 2 + 1, p.second * 2 + (ll)p.first * mid + mid };
    } else {
        const auto p = solve(l, mid, k);
        return { p.first * 2, p.second * 2 + (ll)p.first * mid };
    }
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        cout << solve(1, n, k).second << '\n';
    }

    return 0;
}
