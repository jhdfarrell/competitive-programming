#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#define fa(i, a, b) for(int (i)=(a); (i)<=(b); ++(i))
#define fb(i, a, b) for(int (i)=(a); (i)>=(b); --(i))
#define emp(x) memset(x, 0, sizeof(x))
#define inEdges(u, vw, mp) for(int vw=mp.head[u]; vw; vw=mp.edges[vw].nxt)
using namespace std;

typedef long long ll;

#define SUBMIT

void read(int &rtn) {
    char c = getchar();
    bool rev = false;
    rtn = 0;
    while (c < '0' || c > '9')
        rev |= (c == '-'), c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48;
}

constexpr int maxn = 1010, mod = 998244353;
constexpr int maxm = 25;

int pow2[maxn];
inline int myMod(ll x) {
    if (x < 0) {
        x += mod;
        if (x < 0) x += mod;
        if (x < 0) x += mod;
    } else {
        if (x >= mod) x -= mod;
        if (x >= mod) x -= mod;
        if (x >= mod) x -= mod;
    }
    if (x >= 0 && x < mod) return x;
    x = x % mod + mod;
    return x >= mod ? x - mod : x;
}
inline int myMod(int x) {
    if (x < 0) {
        x += mod;
        if (x < 0) x += mod;
        if (x < 0) x += mod;
    } else {
        if (x >= mod) x -= mod;
        if (x >= mod) x -= mod;
        if (x >= mod) x -= mod;
    }
    if (x >= 0 && x < mod) return x;
    x = x % mod + mod;
    return x >= mod ? x - mod : x;
}

int a[maxn], c[maxn], f[maxn][maxn];

bool vis[maxm];
int na = 0, nb = 0, cha[maxm], chb[maxm];
void dfs2(int ind, int targ, int cols, int &ans) {
    if (ind == targ) {
        emp(vis);
        fa(i, 1, nb) vis[chb[i]] = true;
        fa(i, 1, na) if (!vis[cha[i]]) return;
        int prod = 1;
        fa(i, 1, nb) prod = myMod((ll)prod * a[chb[i]]);
        ans = myMod(ans + (ll)cols * prod);
        return;
    }
    dfs2(ind + 1, targ, cols, ans);
    chb[++nb] = ind;
    dfs2(ind + 1, targ, cols, ans);
    --nb;
}
void dfs1(int ind, int targ, int &ans) {
    if (ind == targ) {
        int cols = 0;
        for (int i = 1, lst = -1; i <= na; ++i, lst = cha[i - 1])
            if (!(~lst) || c[cha[i]] != c[lst]) ++cols;
        dfs2(1, targ, cols, ans);
        return;
    }
    dfs1(ind + 1, targ, ans);
    cha[++na] = ind;
    dfs1(ind + 1, targ, ans);
    --na;
}

int main() {
    #ifdef SUBMIT
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    const string filename = "subseq";
    freopen((filename + string(".in")).c_str(), "r", stdin);
    freopen((filename + string(".my")).c_str(), "w", stdout);
    #else
    ios::sync_with_stdio(1);
    #endif

    pow2[0] = 1;
    for (int i = 1; i < maxn; ++i)
        pow2[i] = myMod(pow2[i - 1] << 1);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        bool flag = true;
        fa(i, 1, n) cin >> c[i], flag &= (c[i] == 0);
        fa(i, 1, n) cin >> a[i];
        if (flag) {
            int ans = 0;
            for (int s = 0; s <= n; ++s) f[0][s] = 1;
            for (int s = 1; s <= n; ++s) {
                for (int i = 1; i <= n; ++i) {
                    f[s][i] = myMod(f[s][i - 1] + (ll)f[s - 1][i - 1] * a[i]);
                }
                ans = myMod(ans + (ll)(pow2[s] - 1) * f[s][n]);
            }
            cout << ans << '\n';
        } else {
            int ans = 0;
            dfs1(1, n + 1, ans);
            cout << ans << '\n';
        }
    }

    return 0;
}