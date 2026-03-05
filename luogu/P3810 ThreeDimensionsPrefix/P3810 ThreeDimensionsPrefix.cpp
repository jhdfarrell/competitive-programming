// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstring>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <functional>
using namespace std;
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define per(i, r, l) for (int i = l; i <= r; ++i)
#define mp(a, b) make_pair(a, b)
#define fi first
#define se second

constexpr int maxn = 500010, maxx = 500010, offset = 0;

struct TreeArr {
    int arr[maxx];
    constexpr int lowbit(const int x) { return x & -x; }
    inline void add(int x, const int d) {
        for (; x < maxx; x += lowbit(x))
            arr[x] += d;
    }
    inline int query(int x) {
        int rtn = 0;
        for (; x; x -= lowbit(x))
            rtn += arr[x];
        return rtn;
    }
} tree;

struct Pos {
    int x, y, z, idx;
    static function<bool(Pos &, Pos &)> cmpX;
    static function<bool(Pos &, Pos &)> cmpY;
} pos[maxn];
int ans[maxn], out[maxn];
function<bool(Pos&, Pos&)> Pos::cmpX = [](Pos &a, Pos &b) { return a.x != b.x ? a.x < b.x : a.y != b.y ? a.y < b.y : a.z < b.z; };
function<bool(Pos&, Pos&)> Pos::cmpY = [](Pos &a, Pos &b) { return a.y < b.y; };

void cdq(const int l, const int r) {
    if (l == r) return;
    const int mid = l + r >> 1;
    cdq(l, mid), cdq(mid + 1, r);

    sort(pos + l, pos + mid + 1, Pos::cmpY), sort(pos + mid + 1, pos + r + 1, Pos::cmpY);
    int j = l;
    for (int i = mid + 1; i <= r; ++i) {
        while (j <= mid && pos[j].y <= pos[i].y)
            tree.add(pos[j++].z + offset, 1);
        ans[pos[i].idx] += tree.query(pos[i].z + offset);
    }
    map<pair<int, pair<int, int>>, int> mp;
    rep(i, mid + 1, r) ++mp[mp(pos[i].x, mp(pos[i].y, pos[i].z))];
    rep(i, l, mid) ans[pos[i].idx] += mp[mp(pos[i].x, mp(pos[i].y, pos[i].z))];
    while (j > l)
        tree.add(pos[--j].z + offset, -1);
    return;
}

int main() {
    #ifdef oNLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n, k; cin >> n >> k;
    rep(i, 1, n) cin >> pos[i].x >> pos[i].y >> pos[i].z, pos[i].idx = i;
    sort(pos + 1, pos + n + 1, Pos::cmpX);
    cdq(1, n);
    rep(i, 1, n) ++out[ans[i]];
    rep(i, 0, n - 1) cout << out[i] << '\n';

    return 0;
}