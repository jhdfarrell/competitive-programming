#include <iostream>
#include <algorithm>
#include <cstring>
#define TEST

using namespace std;

constexpr int maxn = 21, maxm = 11, maxs = 101;

inline int len(int num) {
    int rtn = 0;
    while (num)
        num >>= 1, ++rtn;
    return rtn;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    #endif
    
    int N, M;
    int s[maxn], t[maxn], c[maxn];
    int a[maxm], b[maxm], p[maxm], m[maxm];
    int diff[maxs];
    
    cin >> N >> M;
    for (int i = 1; i <= N; ++i)
        cin >> s[i] >> t[i] >> c[i];
    for (int i = 1; i <= M; ++i)
        cin >> a[i] >> b[i] >> p[i] >> m[i];
    
    int ans = 0x7fffffff;
    for (int i = 0; i <= 0b1111111111; ++i) {
        if (len(i) > M)
            break;
        
        memset(diff, 0, sizeof(diff));
        
        int cost = 0;
        for (int cond = 1, state = i; cond <= M; ++cond, state >>= 1) {
            if (!(state & 1))
                continue;
            diff[a[cond]] += p[cond], diff[b[cond] + 1] -= p[cond];
            cost += m[cond];
        }
        
        for (int i = 2; i <= maxs; ++i)
            diff[i] += diff[i - 1];

        bool valid = true;
        for (int cow = 1; cow <= N; ++cow) {
            for (int j = s[cow]; j <= t[cow]; ++j) {
                if (diff[j] < c[cow]) {
                    valid = false;
                    break;
                }
            }
            if (!valid)
                break;
        }
        
        if (valid)
            ans = min(ans, cost);
    }

    cout << ans;

    #ifndef TEST
    while (1);
    #endif
    
    return 0;
}