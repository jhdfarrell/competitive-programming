#include <iostream>
#define reg register
#ifndef ONLINE_JUDGE
#define DEBUG
#endif

using namespace std;

constexpr int maxn = 10000002;

int a[maxn], pre[maxn], bef[maxn], aft[maxn], pos[maxn];
int que[maxn];

int main() {
#ifdef ONLINE_JUDGE
    cin.tie(0);
    cout.tie(0);
#endif

    reg int n, k, cnt = 0, ans = 0;
    cin >> n >> k;
    getchar();
    reg int mn = 0;
    for (reg int i = 1; i <= n; ++i) {
        a[i] = getchar();
        if (a[i] == '-') {
            a[i] = -1;
            getchar();
        } else if (a[i] == '1') {
            a[i] = 1;
        } else {
            a[i] = -1;
            pos[++cnt] = i;
        }
        mn = min(mn, pre[i] = pre[i - 1] + a[i]);
        bef[i] = pre[i] - mn;
        ans = max(ans, bef[i]);
        getchar();
    }
    reg int suf = 0;
    mn = 0;
    for (reg int i = n; i; --i) {
        mn = min(mn, suf += a[i]);
        aft[i] = suf - mn;
    }

    reg int *lt = que + 1, *rt = que, tmp;
    for (reg int i = 1; i < k; ++i) {
        for (; lt <= rt && pre[pos[*rt]] + aft[pos[*rt] + 1] <= pre[pos[i]] + aft[pos[i] + 1] + (i - *rt << 1); )
            --rt;
        *++rt = i;
        tmp = pos[1] - 1;
#ifdef DEBUG
        cout << pos[i] << ' ' << tmp << ' ' << *lt << ' ' << *rt << ' ' << ans << '\n';
        cout << pre[pos[*lt]] << ' ' << pre[tmp] << ' ' << bef[tmp] << ' ' << aft[pos[*lt] + 1] << ' ' << (*lt << 1) << '\n';
#endif
    }
    for (reg int i = k; i <= cnt; ++i) {
        if (lt <= rt && *lt <= i - k)
            ++lt;
        for (; lt <= rt && pre[pos[*rt]] + aft[pos[*rt] + 1] <= pre[pos[i]] + aft[pos[i] + 1] + (i - *rt << 1); )
            --rt;
        *++rt = i;
        tmp = pos[i - k + 1] - 1;
        ans = max(ans, pre[pos[*lt]] - pre[tmp] + bef[tmp] + aft[pos[*lt] + 1] + (*lt - i + k << 1));
#ifdef DEBUG
        cout << pos[i] << ' ' << tmp << ' ' << *lt << ' ' << *rt << ' ' << ans << '\n';
        cout << pre[pos[*lt]] << ' ' << pre[tmp] << ' ' << bef[tmp] << ' ' << aft[pos[*lt] + 1] << ' ' << (*lt - i + k << 1) << '\n';
#endif
    }
    for (reg int i = cnt + 1; i < cnt + k; ++i) {
        if (*lt <= i - k)
            ++lt;
        tmp = pos[i - k + 1] - 1;
        ans = max(ans, pre[pos[*lt]] - pre[tmp] + bef[tmp] + aft[pos[*lt] + 1] + (*lt - i + k << 1));
    }

    cout << ans;

#ifndef ONLINE_JUDGE
    while (1);
#endif

    return 0;
}