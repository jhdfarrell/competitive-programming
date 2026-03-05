#include <cstdio>
#include <vector>
#define reg register

constexpr int maxn = 30010;
constexpr int maxm = 30010;
constexpr int ln_batch = 8;
constexpr int log_ln_batch = 3;
constexpr int max_ln_bit_set = (30000 >> log_ln_batch) + 10;

struct Conj {
    int u, v, next, next_rev;
}cons[maxm];
int head[maxn], tail[maxn], from[maxn];
inline void addConj(const int u, const int v, int &cnt) {
    cons[++cnt] = { u,v,head[u],tail[v] };
    head[u] = cnt, tail[v] = cnt, ++from[u];
}

int st_xor[1 << ln_batch][1 << ln_batch];
int pre_ans[1 << ln_batch];

struct BitSet {
    unsigned char vis[max_ln_bit_set] = {};
    inline void operator|=(const BitSet &oth) {
        for (reg int i = 0; i < max_ln_bit_set; ++i) {
            vis[i] = st_xor[vis[i]][oth.vis[i]];
        }
    }
    inline void activate(const int ind) {
        const reg int tmp = ind >> log_ln_batch;
        vis[tmp] = vis[tmp] | 1 << (ind & ln_batch - 1);
    }
    inline const int bitCount() const {
        reg int cnt = 0;
        for (reg int i = 0; i < max_ln_bit_set; ++i) {
            cnt += pre_ans[vis[i]];
        }
        return cnt;
    }
};
BitSet *ld;

inline int read() {
    reg int rtn = 0;
    reg char c;
    for (c = getchar(); c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = (rtn << 3) + (rtn << 1) + c - 48;
    return rtn;
}

int zero_out[maxn];
inline void revTopoSort(int &n) {
    reg int l_zero_out = 1, r_zero_out = 0;
    for (reg int i = 1; i <= n; ++i) {
        ld[i].activate(i);
    }
    for (reg int i = 1; i <= n; ++i) {
        if (!from[i])
            zero_out[++r_zero_out] = i;
    }
    for (reg int cur; l_zero_out <= r_zero_out; ) {
        cur = zero_out[l_zero_out++];
        for (reg int j = tail[cur]; j; j = cons[j].next_rev) {
            ld[cons[j].u] |= ld[cur];
            if (!--from[cons[j].u])
                zero_out[++r_zero_out] = cons[j].u;
        }
    }
}

int main() {
    for (reg int i = 0, j, cnt; i < (1 << ln_batch); ++i) {
        cnt = 0;
        for (int j = i; j; j -= j & -j)
            ++cnt;
        pre_ans[i] = cnt;
    }
    for (reg int i = 0; i < (1 << ln_batch); ++i) {
        for (reg int j = 0; j < (1 << ln_batch); ++j) {
            st_xor[i][j] = i | j;
        }
    }

    ld = new BitSet[maxn];

    reg int n, m, cnt_conj = 0;
    
    n = read(); m = read();
    for (reg int i = 1, u, v; i <= m; ++i) {
        u = read(); v = read();
        addConj(u, v, cnt_conj);
    }
    revTopoSort(n);

    for (reg int i = 1; i <= n; ++i) {
        printf("%d\n", ld[i].bitCount());
    }

    delete[] ld;
#ifndef ONLINE_JUDGE
    while (1);
#endif

    return 0;
}