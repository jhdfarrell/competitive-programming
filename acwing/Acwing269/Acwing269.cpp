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

constexpr int maxn = 12000, maxsqrtn = 110, maxtriesize = 400000, mlg = 31, ext = 10;

int n, m, arr[maxn + ext], presum[maxn + ext];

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
    
    int sum = 0;
    pre.add(0, 0);
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
        pre.add(sum ^= arr[i], i);
        presum[i] = sum;
    }
}

int block_size, block_num, lb[maxsqrtn + ext], rb[maxsqrtn + ext], maxsub[maxsqrtn + ext][maxsqrtn + ext];
void divide() {
    block_size = max((int)sqrt(n), (int)2), block_num = (n + block_size - 1) / block_size;
    for (int i = 1; i <= block_num; ++i)
        lb[i] = rb[i - 1] + 1, rb[i] = min(rb[i - 1] + block_size, n);
    for (int i = 1; i <= block_num; ++i) {
        for (int j = i; j <= block_num; ++j) {
            maxsub[i][j] = maxsub[i][j - 1];
            for (int k = lb[j]; k <= rb[j]; ++k) {
                maxsub[i][j] = max(pre.getmax(presum[k], lb[i] - 1, k), maxsub[i][j]);
            }
        }
    }
}

void queries() {
    int x, y, lstans = 0;
    while (m--) {
        cin >> x >> y;
        x = (x + lstans) % n + 1, y = (y + lstans) % n + 1;
        if (x > y) swap(x, y);
        
        const int blockx = (x - 1) / block_size + 1, blocky = (y - 1) / block_size + 1;
        lstans = maxsub[blockx + 1][blocky - 1];
        for (int i = max(lb[blocky], x); i <= y; ++i) {
            lstans = max(pre.getmax(presum[i], x - 1, i), lstans);
        }
        for (int i = x; i <= min(rb[blockx], y); ++i) {
            lstans = max(pre.getmax(presum[i - 1], i, y), lstans);
        }
        cout << lstans << '\n';
    }
}

signed main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input();
    divide();
    queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}