#include <iostream>
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>

#ifndef ONLINE_JUDGE
#define ONLINE_JUDGE
#endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 200010;

int n, tree[maxn], val[maxn], pre_go[maxn], suf_go[maxn];

constexpr int lowbit(int x) { return x & -x; }
void clear() {
    for (int i = 1; i <= n; ++i)
        tree[i] = 0;
}
void add(int x, int a) {
    for (; x <= n; x += lowbit(x))
        tree[x] += a;
}
int ask(int x) {
    int rtn = 0;
    for (; x; x -= lowbit(x))
        rtn += tree[x];
    return rtn;
}

int binarySearch(int x) {
    int far_r, lt = x + 1, rt = n, mid, corr = ask(x);
    while (lt <= rt) {
        mid = lt + rt >> 1;
        if (ask(mid) == corr)
            lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

void merge(int l, int r) {
    if (!l || r > n) return;
    int diff = ask(r) - ask(l), far_r = binarySearch(r);
    add(r, -diff), add(far_r + 1, diff);
}

void separate(int l, int r) {
    if (!l || r > n) return;
    int diff = r - ask(l), far_r = binarySearch(r);
    add(r, diff), add(far_r + 1, -diff);
}

bool error(int i) {
    return !i || i > n || pre_go[binarySearch(i)] > binarySearch(i) || suf_go[ask(i)] < ask(i);
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T, Q; cin >> T;
    string opers;
    while (T--) {
        cin >> n >> Q;
        for (int i = 1; i <= n; ++i)
            cin >> val[i];
        pre_go[0] = 0;
        for (int i = 1; i <= n; ++i)
            pre_go[i] = max(pre_go[i - 1], val[i]);
        suf_go[n + 1] = n + 1;
        for (int i = n; i; --i)
            suf_go[i] = min(suf_go[i + 1], val[i]);
        cin >> opers;
        opers = " " + opers + " ";
        clear();
        for (int i = 1; i <= n; ++i)
            add(i, i), add(i + 1, -i);
        for (int i = 2; i <= n; ++i)
            if (opers[i - 1] != 'L' || opers[i] != 'R')
                merge(i - 1, i);
        int err_left = 0;
        for (int i = 1; i <= n; ++i)
            if (ask(i) == i && error(i))
                ++err_left;
        while (Q--) {
            int x; cin >> x;
            
            int err_bef = 0;
            if (x > 1 && ask(x) != ask(x - 1))
                err_bef += error(x - 1);
            err_bef += error(x);
            if (x < n && ask(x) != ask(x + 1))
                err_bef += error(x + 1);

            opers[x] = (opers[x] == 'R' ? 'L' : 'R');
            if (x > 1) {
                if (opers[x - 1] == 'L' && opers[x] == 'R')
                    separate(x - 1, x);
                else merge(x - 1, x);
            }
            if (x < n) {
                if (opers[x] == 'L' && opers[x + 1] == 'R')
                    separate(x, x + 1);
                else merge(x, x + 1);
            }
            
            int err_aft = 0;
            if (x > 1 && ask(x) != ask(x - 1))
                err_aft += error(x - 1);
            err_aft += error(x);
            if (x < n && ask(x) != ask(x + 1))
                err_aft += error(x + 1);
            err_left += err_aft - err_bef;
            if (!err_left) cout << "YES\n";
            else cout << "NO\n";
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}