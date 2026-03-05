#include <iostream>
#include <cstdio>
#include <cmath>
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
typedef unsigned int uint;
#define int uint

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 600000, mlg = 31, ext = 10;

int n, m, presum[maxn + ext];

struct Trie {
    int mx_val = 0;
    Trie *ch[2] = { nullptr, nullptr };

    void insert(const Trie *lst, const int x, const int ind, const int val) {
        if (lst != nullptr)
            ch[!(x & 1)] = lst->ch[!(x & 1)];
        if (ind == mlg) {
            if (lst != nullptr)
                ch[x & 1] = lst->ch[x & 1];
        } else ch[x & 1] = new Trie(), ch[x & 1]->insert(lst != nullptr ? lst->ch[x & 1] : nullptr, x >> 1, ind + 1, val);
        mx_val = val;
        if (ch[0] != nullptr) mx_val = max(ch[0]->mx_val, mx_val);
        if (ch[1] != nullptr) mx_val = max(ch[1]->mx_val, mx_val);
    }
    int dfsGetmax(const int x, const int lb, const int ind) {
        if (ch[!(x & 1)] != nullptr && ch[!(x & 1)]->mx_val >= lb) {
            return 1 << mlg - ind - 1 | ch[!(x & 1)]->dfsGetmax(x >> 1, lb, ind + 1);
        } else if (ch[x & 1] != nullptr && ch[x & 1]->mx_val >= lb) {
            return ch[x & 1]->dfsGetmax(x >> 1, lb, ind + 1);
        } else {
            if (ind != mlg)
                while (true);
            else return 0;
        }
    }
};

struct PermaTries {
    Trie *roots[maxn + ext] = { };
    static int bireverse(int x) {
        int rev_x = 0;
        for (int i = 0; i < mlg; ++i)
            rev_x = rev_x << 1 | (x & 1), x >>= 1;
        return rev_x;
    }
    void add(const int x, int ind) {
        ++ind;
        int rev_x = bireverse(x);
        (roots[ind] = new Trie)->insert(roots[ind - 1], rev_x, 0, ind);
    }
    int getmax(const int x, int lb, int rb) {
        ++lb, ++rb;
        int rev_x = bireverse(x);
        return roots[rb]->dfsGetmax(rev_x, lb, 0);
    }
} pre;

void input() {
    cin >> n >> m;

    presum[0] = 0;
    pre.add(0, 0);
    for (int i = 1, inp; i <= n; ++i) {
        cin >> inp;
        pre.add(presum[i] = presum[i - 1] ^ inp, i);
    }
}
void queries() {
    char opt;
    int l, r, x;
    pre.add(0, 0);
    while (m--) {
        cin >> opt;
        if (opt == 'A') {
            cin >> x;
            presum[n + 1] = presum[n] ^ x;
            pre.add(presum[n + 1], n + 1);
            ++n;
        } else {
            cin >> l >> r >> x;
            cout << pre.getmax(x ^ presum[n], l - 1, r - 1) << '\n';
        }
    }
}

signed main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}