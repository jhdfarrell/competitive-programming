// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
#define mp make_pair
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3fffffff;
constexpr ll inf_ll = 0x3fffffffffffffffLL;

constexpr int mod = 1000000007;
int fstpow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod, exp >>= 1;
    }
    return rtn;
}
int rev(int n) {
    return fstpow(n, mod - 2);
}
int supermod(int x) {
    return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
}
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

constexpr int maxn = 100010, maxlen = 3000010;

constexpr int calc(const char c) { return (c >= 'a' && c <= 'z' ? c - 'a' : (c >= 'A' && c <= 'Z' ? c - 'A' + 26 : c - '0' + 52)); }

struct Trie {
    struct Node {
        int cnt, nxt[62];
    } nodes[maxlen];
    int cnt_node;

    inline void insert(const string& s) {
        int x = 1;
        for (const char c : s) {
            const int tc = calc(c);
            if (!nodes[x].nxt[tc]) {
                nodes[x].nxt[tc] = ++cnt_node;
                memset(nodes[cnt_node].nxt, 0, sizeof(int) * 62);
                nodes[cnt_node].cnt = 0;
            }
            x = nodes[x].nxt[tc];
            nodes[x].cnt += 1;
        }
    }

    inline int query(const string& s) {
        int x = 1;
        for (const char c : s) {
            const int tc = calc(c);
            x = nodes[x].nxt[tc];
            if (!x)
                return 0;
        }
        return nodes[x].cnt;
    }
} trie;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;

        trie.cnt_node = 1;
        memset(trie.nodes[1].nxt, 0, sizeof(int) * 62);
        trie.nodes[1].cnt = 0;

        rep(i, 1, n) {
            string str;
            cin >> str;
            trie.insert(str);
        }
        rep(i, 1, q) {
            string ask;
            cin >> ask;
            const int ans = trie.query(ask);
            cout << ans << '\n';
        }
    }

    return 0;
}