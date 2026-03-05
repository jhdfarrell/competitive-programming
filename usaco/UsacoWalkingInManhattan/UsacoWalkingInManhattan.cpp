#include <iostream>
#include <algorithm>
#include <utility>

#define f first
#define s second

#ifdef ONLINE_JUDGE
#define TEST
#else
// #define TEST
#endif

#ifdef TEST
// #define FIO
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

int n, q;

int nv, nh;
int vs[maxn], hs[maxn];

int n_v_alt[2], n_h_alt[2];
int vs_alt[2][maxn], hs_alt[2][maxn];

inline void alt(const int a[], int a_alt[2][maxn], int cnt[2], const int n) {
    for (int i = 1; i <= n; ++i)
        if (a[i] & 1)
            a_alt[0][++cnt[0]] = a[i];
        else a_alt[1][++cnt[1]] = a[i];
}

constexpr int abs(const int x) {
    return x < 0 ? -x : x;
}
constexpr ll dist(const pair<int, int> p1, const pair<int, int> p2) {
    return abs(p1.f - p2.f) + abs(p1.s - p2.s);
}

pair<bool, pair<int, int>> findNxtIntersection(const int x, const int y, const int t) {
    const int *vc = lower_bound(vs + 1, vs + nv + 1, x);
    const int *hc = lower_bound(hs + 1, hs + nh + 1, y);
    if (*vc == x) {
        if (hc == hs + nh + 1 || dist({ *vc, *hc }, { x, y }) > t)
            return { false, { *vc, y + t } };
        return { true, { *vc, *hc } };
    } else {
        if (vc == vs + nv + 1 || dist({ *vc, *hc }, { x, y }) > t)
            return { false, { x + t, *hc } };
        return { true, { *vc, *hc } };
    }
}

pair<int, int> check(const pair<int, int> p, const int jump, const bool parity, const int t) {
    const int v[2] = { lower_bound(vs_alt[0] + 1, vs_alt[0] + n_v_alt[0] + 1, p.f) - vs_alt[0],
    lower_bound(vs_alt[1] + 1, vs_alt[1] + n_v_alt[1] + 1, p.f) - vs_alt[1] };
    const int h[2] = { lower_bound(hs_alt[0] + 1, hs_alt[0] + n_h_alt[0] + 1, p.s) - hs_alt[0],
    lower_bound(hs_alt[1] + 1, hs_alt[1] + n_h_alt[1] + 1, p.s) - hs_alt[1] };

    const bool vc = (vs_alt[1][v[1]] == p.f), hc = (hs_alt[1][h[1]] == p.s);

    pair<int, int> des;
    if (parity) {
        int j = jump + 1 >> 1, k = j >> 1;
        if (j & 1) {
            if (v[!vc] + k > n_v_alt[!vc])
                return { -1, -1 };
            else des.f = vs_alt[!vc][v[!vc] + k];
        } else {
            if (v[vc] + k > n_v_alt[vc])
                return { -1, -1 };
            else des.f = vs_alt[vc][v[vc] + k];
        }
        j = jump >> 1, k = j >> 1;
        if (j & 1) {
            if (h[!hc] + k > n_h_alt[!hc])
                return { -1, -1 };
            else des.s = hs_alt[!hc][h[!hc] + k];
        } else {
            if (h[hc] + k > n_h_alt[hc])
                return { -1, -1 };
            else des.s = hs_alt[hc][h[hc] + k];
        }
    } else {
        int j = jump >> 1, k = j >> 1;
        if (j & 1) {
            if (v[!vc] + k > n_v_alt[!vc])
                return { -1, -1 };
            else des.f = vs_alt[!vc][v[!vc] + k];
        } else {
            if (v[vc] + k > n_v_alt[vc])
                return { -1, -1 };
            else des.f = vs_alt[vc][v[vc] + k];
        }
        j = jump + 1 >> 1, k = j >> 1;
        if (j & 1) {
            if (h[!hc] + k > n_h_alt[!hc])
                return { -1, -1 };
            else des.s = hs_alt[!hc][h[!hc] + k];
        } else {
            if (h[hc] + k > n_h_alt[hc])
                return { -1, -1 };
            else des.s = hs_alt[hc][h[hc] + k];
        }
    }
    const int ct = dist(p, des);
    if (ct > t)
        return { -1, -1 };
    if (ct + parity & 1)
        des.f += t - ct;
    else des.s += t - ct;
    return des;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> q;
    for (int i = 1, b; i <= n; ++i) {
        char a;
        cin >> a >> b;
        if (a == 'V')
            vs[++nv] = b;
        else hs[++nh] = b;
    }

    sort(vs + 1, vs + nv + 1);
    sort(hs + 1, hs + nh + 1);

    alt(vs, vs_alt, n_v_alt, nv);
    alt(hs, hs_alt, n_h_alt, nh);

    int x, y, t;
    while (q--) {
        cin >> x >> y >> t;
        const auto nr = findNxtIntersection(x, y, t);
        if (!nr.f) {
            cout << nr.s.f << ' ' << nr.s.s << '\n';
            continue;
        }
        t -= dist(nr.s, { x, y });
        const bool parity = dist(nr.s, { x, y }) & 1;
        int lt = 0, rt = n, mid;
        pair<int, int> ck, ans;
        while (lt <= rt) {
            mid = lt + rt >> 1;
            ck = check(nr.s, mid, parity, t);
            if (ck != (pair<int, int>) { -1, -1 })
                ans = ck, lt = mid + 1;
            else rt = mid - 1;
        }
        cout << ans.f << ' ' << ans.s << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}