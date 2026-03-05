#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define SUBMIT
#endif

#ifndef SUBMIT
#define SUBMIT
#endif

using namespace std;

constexpr int maxn = 300007;

int pts[maxn];

int main() {
    char c;
    bool oneLft, oneRt;
    int n, cnt, mn_ind, t, ans;
    
    cin >> n;
    do c = getchar();
    while (c != '1' && c != '0');
    cnt = 1;
    for (int i = 1; i <= n; ++i) {
        if (i == 1)
            oneLft = (c == '1');
        else if (i == n)
            oneRt = (c == '1');
        if (c == '1') ++pts[cnt];
        else if (pts[cnt]) ++cnt;
        c = getchar();
    }
    if (!pts[cnt]) --cnt;

    if (!cnt) {
        cout << 0;
    #ifndef SUBMIT
        while (1);
    #endif
        return 0;
    }
    
    t = 0x7fffffff;
    for (int i = 1, nt; i <= cnt; ++i) {
        if (i == 1 && oneLft || i == cnt && oneRt) {
            nt = pts[i] - 1;
        } else {
            if (pts[i] & 1)
                nt = pts[i] >> 1;
            else {
                nt = (pts[i] >> 1) - 1;
                if (nt < t) {
                    mn_ind = i;
                    t = nt;
                    ans = 2;
                }
            }
        }
        if (nt < t) {
            mn_ind = i;
            t = nt;
            ans = 1;
        }
    }

    for (int i = 1; i <= cnt; ++i) {
        if (i != mn_ind) {
            ans += (pts[i] + (t << 1)) / ((t << 1) + 1);
        }
    }

    cout << ans;
    
#ifndef SUBMIT
    while (1);
#endif

    return 0;
}