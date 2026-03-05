#include <iostream>
#include <cstdio>
#include <bitset>
#include <vector>
#include <algorithm>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;
typedef unsigned long long ull;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 1000010, maxk = 64;

int n, m, c, k;
pair<int, int> req[maxn];
bitset<maxk> list, fixed_dig, a[maxn];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    // freopen("zoo/zoo3.in", "r", stdin);
    // freopen("zoo/my.out", "w", stdout);
    int x, y;
    cin >> n >> m >> x >> k, c = x;
    list = 0;
    for (int i = 1; i <= n; ++i)
        cin >> x, a[i] = x, list |= a[i];
    for (int i = 1; i <= m; ++i) {
        cin >> x >> y;
        req[i] = { y, x };
    }
    
    sort(req + 1, req + m + 1);
    bool bought = false;
    vector<int> tmp;
    fixed_dig = 0;
    for (int i = 1, lst = 0; i <= m; ++i) {
        if (req[i].first == lst) {
            bought |= list[req[i].second];
            tmp.push_back(req[i].second);
        } else {
            if (!bought)
                for (int j : tmp)
                    fixed_dig[j] = true;
            tmp.clear();
            bought = list[req[i].second];
            tmp.push_back(req[i].second);
            lst = req[i].first;
        }
    }
    if (!bought)
        for (int j : tmp)
            fixed_dig[j] = true;
    
    ull ans = 1LL;
    int cnt_double = 0;
    for (int i = 0; i < k; ++i)
        if (!fixed_dig[i])
            ans <<= 1, ++cnt_double;
    if (cnt_double == maxk) {
        if (n) cout << (~0ULL) - (n - 1);
        else cout << "18446744073709551616";
    } else cout << ans - n;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}