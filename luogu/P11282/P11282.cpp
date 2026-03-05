#include <bits/stdc++.h>
#define ONLINE_JUDGE
using namespace std;
typedef long long ll;

inline void read(int& rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

constexpr int maxn = 2000010, inf = 0x3f3f3f3f, maxmlg = 24;

bool ans[maxn];
int pre_min[maxn], pre_max[maxn], suf_min[maxn], suf_max[maxn], fst_below[maxn], fst_above[maxn];
int stmn[maxmlg][maxn], stmx[maxmlg][maxn];

int lg2[maxn];

inline int getMin(int l, int r) {
    if (l > r) return inf;
    const int k = lg2[r - l + 1];
    r = r - (1 << k) + 1;
    return min(stmn[k][l], stmn[k][r]);
}
inline int getMax(int l, int r) {
    if (l > r) return -inf;
    const int k = lg2[r - l + 1];
    l = stmx[k][l], r = stmx[k][r - (1 << k) + 1];
    return max(l, r);
}

inline int binarySearch(int lt, int rt, const bool wantLeft, const int term, const int targ, const bool less, function<bool(int, int, int, bool)> check) {
    assert(!(lt & 1) && !(rt & 1));
    bool succeed = false;
    lt >>= 1, rt >>= 1;
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        const bool ck = (wantLeft ? check(mid << 1, term - 1, targ, less) : check(term + 1, mid << 1, targ, less));
        if (ck) (wantLeft ? lt = mid + 1 : rt = mid - 1), succeed = true;
        else wantLeft ? rt = mid - 1 : lt = mid + 1;
    }
    return !succeed ? wantLeft ? 0 : maxn : (wantLeft ? (lt - 1 << 1) : (rt + 1 << 1));
}

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
#endif

    lg2[1] = 0;
    for (int i = 2; i < maxn; ++i)
        lg2[i] = lg2[i >> 1] + 1;

    int T; read(T);
    while (T--) {
        int n; read(n);
        vector<int> p(n + 1);
        for (int i = 1; i <= n; ++i)
            read(p[i]);

        const int mlg = lg2[n] + 3;

        for (int i = 1; i <= n; ++i)
            stmn[0][i] = stmx[0][i] = p[i];
        for (int k = 1; k < mlg; ++k)
            for (int i = 1; i + (1 << k) - 1 <= n; ++i)
                stmn[k][i] = min(stmn[k - 1][i], stmn[k - 1][i + (1 << k - 1)]),
                stmx[k][i] = max(stmx[k - 1][i], stmx[k - 1][i + (1 << k - 1)]);

        pre_min[0] = -inf, pre_max[0] = inf, suf_min[n + 1] = -inf, suf_max[n + 1] = inf;
        for (int i = 1, cur = n; i <= n; ++i)
            while (cur >= p[i])
                fst_below[cur--] = i;
        for (int i = 1, cur = 1; i <= n; ++i)
            while (cur <= p[i])
                fst_above[cur++] = i;
        for (int i = 2; i < n; i += 2) {
            pre_min[i] = inf, pre_max[i] = -inf;
            
            int lt = 1, rt = n;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                if (getMin((fst_below[mid] | 1) + 1, i) <= mid)
                    rt = mid - 1;
                else lt = mid + 1;
            }
            pre_min[i] = rt + 1;
            
            lt = 1, rt = n;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                if (getMax((fst_above[mid] | 1) + 1, i) >= mid)
                    lt = mid + 1;
                else rt = mid - 1;
            }
            pre_max[i] = lt - 1;
        }
        for (int i = n, cur = n; i >= 1; --i)
            while (cur >= p[i])
                fst_below[cur--] = i;
        for (int i = n, cur = 1; i >= 1; --i)
            while (cur <= p[i])
                fst_above[cur++] = i;
        for (int i = n - 1; i > 1; i -= 2) {
            suf_min[i] = inf, suf_max[i] = -inf;

            int lt = 1, rt = n;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                if (getMin(i, (fst_below[mid] - 1 | 1) - 1) <= mid)
                    rt = mid - 1;
                else lt = mid + 1;
            }
            suf_min[i] = rt + 1;
            
            lt = 1, rt = n;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                if (getMax(i, (fst_above[mid] - 1 | 1) - 1) >= mid)
                    lt = mid + 1;
                else rt = mid - 1;
            }
            suf_max[i] = lt - 1;
        }
        
        for (int i = 1; i <= n; ++i)
            ans[i] = false;
        for (int i = 2; i <= n; i += 2) {
            if (getMin(1, i - 1) < p[i] && p[i] > getMin(i + 1, n))
                // cout << getMin(1, i - 1) << ',' << getMin(i + 1, n) << '\n',
                ans[p[i]] = true;
            else if (getMax(1, i - 1) > p[i] && p[i] < getMax(i + 1, n))
                ans[p[i]] = true;
        }
        for (int i = 1; i <= n; i += 2) {
            auto check = [](const int l, const int r, const int val, const bool less) { return less ? getMin(l, r) < val : getMax(l, r) > val; };
            if (pre_min[i - 1] < p[i] && p[i] > suf_min[i + 1])
                ans[p[i]] = true;
            else if (pre_min[i - 1] < p[i] && p[i] < suf_max[i + 1])
                ans[p[i]] = true;
            else if (pre_max[i - 1] > p[i] && p[i] > suf_min[i + 1])
                ans[p[i]] = true;
            else if (pre_max[i - 1] > p[i] && p[i] < suf_max[i + 1])
                ans[p[i]] = true;
            else if (
                i > 1 && i < n &&
                getMax(1, binarySearch(2, i - 1, true, i, p[i], true, check) - 1) > p[i] &&
                getMax(binarySearch(i + 1, n - 1, false, i, p[i], true, check) + 1, n) > p[i]
                ) {
                assert(max(getMin(binarySearch(2, i - 1, true, i, p[i], true, check), i - 1), getMin(i + 1, binarySearch(i + 1, n - 1, false, i, p[i], true, check))) < p[i]);
                ans[p[i]] = true;
            } else if (
                i > 1 && i < n &&
                getMin(1, binarySearch(2, i - 1, true, i, p[i], false, check) - 1) < p[i] &&
                getMin(binarySearch(i + 1, n - 1, false, i, p[i], false, check) + 1, n) < p[i]
                ) {
                assert(min(getMax(binarySearch(2, i - 1, true, i, p[i], false, check), i - 1), getMax(i + 1, binarySearch(i + 1, n - 1, false, i, p[i], false, check))) > p[i]);
                ans[p[i]] = true;
            }
            // else {
            //     for (int j = 1; j < i && !ans[p[i]]; j += 2)
            //         for (int k = i + 1; k <= n && !ans[p[i]]; k += 2)
            //             ans[p[i]] = (getMin(1, j) < p[i] && getMax(j + 1, i - 1) > p[i] && getMax(i + 1, k) > p[i] && getMin(k + 1, n) < p[i] ||
            //                 getMax(1, j) > p[i] && getMin(j + 1, i - 1) < p[i] && getMin(i + 1, k) < p[i] && getMax(k + 1, n) > p[i]);
            // }
        }

        for (int i = 1; i <= n; ++i)
            putchar(ans[i] ? '1' : '0');
        puts("");
    }
#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}