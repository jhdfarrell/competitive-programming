#include <iostream>
#include <cstdio>
#include <string>
#include <cstring>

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
typedef unsigned int ui;
typedef unsigned long long ull;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 100010, maxm = 200010, inf = 0x3f3f3f3f;
constexpr ui mod = 1000000007;

struct Map {
    struct Edge {
        int u, v, w, nxt;
    } edges[maxm];
    int cnt_edge, head[maxn];
    void clear() {
        cnt_edge = 1;
        memset(head, 0, sizeof(head));
    }
    void add(int u, int v, int w) {
        edges[++cnt_edge] = { u, v, w, head[u] };
        head[u] = cnt_edge;
    }
    void genRev(const Map &oth) {
        clear();
        for (int i = 2; i <= oth.cnt_edge; ++i) {
            const int u = oth.edges[i].u, v = oth.edges[i].v, w = oth.edges[i].w;
            add(v, u, w);
        }
    }
} pos, rev;

int N, M, S, E, L;
bool is_bridge[maxn];
int dis_s[maxn], dis_e[maxn], chain_pt[maxn], chain_eg[maxn], dis_br[maxn];
int pos_ans[maxn], rev_ans[maxn];
ui fr_s[maxn], fr_e[maxn];
ui fr_s_mod[maxn], fr_e_mod[maxn];

constexpr ui myMod(const ull num) {
    return num < mod ? num : num - mod < mod ? num - mod : num % mod;
}

int in[maxn], que[maxn];
void topo(const Map &mp, int dis[], ui fr[], ui fr_mod[]) {
    int lt = 1, rt = 0;
    for (int i = 2; i <= mp.cnt_edge; ++i)
        ++in[mp.edges[i].v];
    for (int i = 1; i <= N; ++i)
        if (!in[i]) que[++rt] = i;
    while (lt <= rt) {
        const int u = que[lt++];
        for (int vw = mp.head[u]; vw; vw = mp.edges[vw].nxt) {
            const int v = mp.edges[vw].v, w = mp.edges[vw].w;
            fr[v] += fr[u];
            fr_mod[v] = myMod(fr_mod[v] + fr_mod[u]);
            dis[v] = min(dis[v], dis[u] + w);
            if (!--in[v]) que[++rt] = v;
        }
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    while (T--) {
        pos.clear();
        memset(fr_s, 0, sizeof(fr_s));
        memset(fr_e, 0, sizeof(fr_e));
        memset(fr_s_mod, 0, sizeof(fr_s_mod));
        memset(fr_e_mod, 0, sizeof(fr_e_mod));
        memset(dis_s, 0x3f, sizeof(dis_s));
        memset(dis_e, 0x3f, sizeof(dis_e));
        memset(dis_br, 0, sizeof(dis_br));
        memset(pos_ans, 0, sizeof(pos_ans));
        memset(rev_ans, 0, sizeof(rev_ans));
        cin >> N >> M >> S >> E >> L;
        ++S, ++E;
        for (int i = 1, u, v, w; i <= M; ++i) {
            cin >> u >> v >> w;
            ++u, ++v;
            pos.add(u, v, w);
        }
        rev.genRev(pos);
        memset(in, 0, sizeof(in));
        dis_s[S] = 0, fr_s[S] = 1, fr_s_mod[S] = 1;
        topo(pos, dis_s, fr_s, fr_s_mod);
        if (dis_s[E] == inf) {
            cout << "-1\n";
            continue;
        }
        memset(in, 0, sizeof(in));
        dis_e[E] = 0, fr_e[E] = 1, fr_e_mod[E] = 1;
        topo(rev, dis_e, fr_e, fr_e_mod);
        chain_pt[1] = S;
        int ind_chain = 1;
        for (int u = S; u != E; ) {
            for (int vw = pos.head[u]; vw; vw = pos.edges[vw].nxt) {
                const int v = pos.edges[vw].v, w = pos.edges[vw].w;
                if (dis_e[u] == dis_e[v] + w) {
                    chain_eg[ind_chain] = vw;
                    chain_pt[++ind_chain] = v;
                    if (fr_s[u] * fr_e[v] == fr_s[E] && myMod((ull)fr_s_mod[u] * fr_e_mod[v]) == fr_s_mod[E])
                        is_bridge[u] = true, dis_br[v] = dis_br[u] + w;
                    else dis_br[v] = dis_br[u];
                    u = v;
                    break;
                }
            }
        }
        for (int i = 1, j = 1; i <= ind_chain; ++i) {
            while (dis_s[chain_pt[i]] - dis_s[chain_pt[j]] > L && !is_bridge[chain_pt[j]]) ++j;
            pos_ans[i] = max(pos_ans[i - 1], dis_br[chain_pt[i]] - dis_br[chain_pt[j]] - max(dis_s[chain_pt[i]] - dis_s[chain_pt[j]] - L, 0));
            while (dis_s[chain_pt[i]] - dis_s[chain_pt[j]] > L) ++j;
        }
        for (int i = ind_chain, j = ind_chain; i; --i) {
            while (dis_s[chain_pt[j]] - dis_s[chain_pt[i]] > L && !is_bridge[chain_pt[j - 1]]) --j;
            rev_ans[i] = max(rev_ans[i + 1], dis_br[chain_pt[j]] - dis_br[chain_pt[i]] - max(dis_s[chain_pt[j]] - dis_s[chain_pt[i]] - L, 0));
            while (dis_s[chain_pt[j]] - dis_s[chain_pt[i]] > L) --j;
        }
        L <<= 1;
        int ans = dis_br[E];
        for (int i = 1, j = 1, double_ans = 0; i <= ind_chain; ++i) {
            while (dis_s[chain_pt[i]] - dis_s[chain_pt[j]] > L && !is_bridge[chain_pt[j]]) ++j;
            double_ans = max(double_ans, dis_br[chain_pt[i]] - dis_br[chain_pt[j]] - max(dis_s[chain_pt[i]] - dis_s[chain_pt[j]] - L, 0));
            while (dis_s[chain_pt[i]] - dis_s[chain_pt[j]] > L) ++j;
            ans = min(min(dis_br[E] - pos_ans[i] - rev_ans[i], dis_br[E] - double_ans), ans);
        }
        cout << ans << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}