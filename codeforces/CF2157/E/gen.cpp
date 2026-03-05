// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define veci vector<int>

int gen(int l, int r) {
    return rand() % (r - l + 1) + l;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    srand(time(NULL));
    cout << "1\n";
    // int n = gen(1, 50);
    // int k = gen(1, max(1, n / 10));
    // cout << n << ' ' << k << '\n';
    // for (int i = 1; i <= n; ++i) cout << gen(1, max(1, n / 10)) << ' ';
    // cout << '\n';

    int n = gen(5, 8);
    int k = gen(1, max(1, n / 2));
    vector<int> occ(n * 2, 0);
    for (int i = 1; i <= n * 2; ++i)
        occ[i] = (gen(1, 3) == 1 ? gen(k, n) : gen(0, k - 1));
    occ[gen(1, n * 2)] = n;
    int m = 0;
    for (int i = 1; i <= n * 2; ++i)
        m += occ[i];
    cout << m << ' ' << k << '\n';
    for (int i = 1;i <= n * 2;++i) {
        for (int j = 1; j <= occ[i]; ++j)
            cout << i << ' ';
    }
    cout << '\n';

    return 0;
}