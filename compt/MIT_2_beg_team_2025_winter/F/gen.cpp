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
    auto gen = [](int l, int r) {
        return rand() % (r - l + 1) + l;
    };
    int T = 1;
    cout << T << '\n';
    while (T--) {
        int m = gen(0, 7);
        int i = gen(0, 10 - m);
        int t = gen(0, 10 - m - i);
        cout << m << ' ' << i << ' ' << t << '\n';
    }

    return 0;
}