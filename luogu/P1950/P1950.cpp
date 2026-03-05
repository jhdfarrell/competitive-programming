#include <iostream>
#include <cstdlib>
#include <stack>
using namespace std;

typedef long long LL;

const int maxn = 1007;

int n, m, a[maxn], r[maxn];
LL ans;

stack<int> stk;

int main() {
    cin >> n >> m;
    register char c;
    for (register int i = 1; i <= n; i++) {
        for (register int j = 1; j <= m; j++) {
            cin >> c;
            a[j] = (c == '.' ? a[j] + 1 : 0);
            while (!stk.empty() && a[j] <= a[stk.top()]) {
                r[stk.top()] = j;
                stk.pop();
            }
            stk.push(j);
        }
        while (!stk.empty()) {
            r[stk.top()] = m + 1;
            stk.pop();
        }
        for (register int j = m; j >= 1; j--) {
            while (!stk.empty() && a[j] < a[stk.top()]) {
                ans += (r[stk.top()] - stk.top()) * (stk.top() - j) * a[stk.top()];
                stk.pop();
            }
            stk.push(j);
        }
        while (!stk.empty()) {
            ans += (r[stk.top()] - stk.top()) * stk.top() * a[stk.top()];
            stk.pop();
        }
        // for (int i = 1; i <= m; i++)
            // printf("%d,%d ", l[i], r[i]);
        // printf("%lld", ans);
    }

    printf("%lld", ans);

#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif

    return 0;
}