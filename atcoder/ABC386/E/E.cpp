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

constexpr int maxn = 1000010;

int n, k;
ll arr[maxn];

void dfs(int ind, int targ, ll cur, ll &ans, int lst = 0) {
    // if (k - ind + 1 > n - lst) return;
    if (ind == targ + 1) {
        if (cur > ans)
            ans = cur;
        return;
    }
    const int up_lim = n - (targ - ind);
    for (int i = lst + 1; i <= up_lim; ++i) {
        dfs(ind + 1, targ, cur ^ arr[i], ans, i);
    }
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif
    
    cin >> n >> k;
    rep(i, 1, n) cin >> arr[i];
    // rep(i, 1, n) arr[i] = rand();
    ll ans = 0LL;
    if (k < n / 2)
        dfs(1, k, 0, ans);
    else {
        ll cur = 0LL;
        rep(i, 1, n) cur ^= arr[i];
        dfs(1, n - k, cur, ans);
    }
    cout << ans << '\n';

    return 0;
}
