#include <cstdio>
#include <deque>
#include <vector>
#define a(x) (*s4)[x]

using namespace std;

typedef long long LL;

const short maxn = 7107;
const LL inf = 0x7fffffffffffffff;

short T, n;
vector<short> ts[maxn];
vector<LL> dp[maxn];
vector<short>* s1;
vector<LL>* s2, * s3, * s4;

short p, i, k;
short lb, rb;
LL tmp;
deque<short> que[maxn];

bool flag = 0;

inline LL min(LL& aa, LL& bb) {
    return aa < bb ? aa : bb;
}

int main() {
    for (i = 0; i < maxn; i++) {
        ts[i].resize(maxn - i);
        dp[i].resize(maxn - i);
    }
    s4 = dp + 1;

    scanf("%hd", &T);
    while (T--) {
        scanf("%hd", &n);

        for (i = 1; i <= n; i++) {
            scanf("%lld", &dp[1][i]);
            que[i].clear();
        }

        s2 = dp + 2;
        for (rb = 3; rb <= n; rb++) {
            lb = rb - 2;
            que[rb].push_back(lb);
            (*s2)[lb] = a(lb) + a(lb + 1);
        }
        for (p = 2; 1 + p <= n; p++) {
            k = (2 + p - 1) >> 1;

            s1 = ts + p;
            s3 = s2;
            s2 = dp + p;
            for (i = 1; i + p <= n; i++) {
                rb = i + p, lb = i;
                for (; k <= rb - 2 && dp[rb - k - 1][k + 1] >= dp[k - i][i]; k++);
                ts[rb - i][i] = k - 1;
                if (p == 2)
                    continue;
                while (!que[rb].empty() && que[rb].front() > (*s1)[lb])
                    que[rb].pop_front();
                tmp = (*s3)[lb + 1] + a(lb);
                while (!que[rb].empty() && a(que[rb].back()) + dp[rb - que[rb].back() - 1][que[rb].back() + 1] >= tmp)
                    que[rb].pop_back();
                que[rb].push_back(lb);
                (*s2)[lb] = min(a(que[rb].front()) + dp[rb - que[rb].front() - 1][que[rb].front() + 1], a((*s1)[lb] + 1) + dp[(*s1)[lb] + 1 - lb][lb]);
                // printf("%hd %hd %hd %hd %lld\n", lb, rb, que[rb].size(), (*s1)[lb], (*s2)[lb]);
            }
        }
        
        printf("%lld\n", dp[n - 1][1]);
    }

#ifndef ONLINE_JUDGE
    main();
#endif

    return 0;
}