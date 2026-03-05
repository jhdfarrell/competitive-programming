#include <iostream>
#include <stack>
#include <algorithm>
#include <map>
#define reg register
using namespace std;

const int maxn = 250006;

int n, ans, a[maxn], l[maxn], r[maxn], fe[maxn], sorted[maxn];
stack<int> stk;
map<int, bool> mp[maxn];

int main() {
    scanf("%d", &n);
    reg int i, j, inp;
    for (i = 1; i <= n; i++) {
        scanf("%d%d", &inp, &inp);
        a[i] = sorted[i] = inp;
    }
    sort(sorted + 0, sorted + 1 + n);
    int ln = unique(sorted + 0, sorted + 1 + n) - sorted - 1;
    for (int i = 0; i <= n; i++)
        a[i] = lower_bound(sorted + 0, sorted + 1 + ln, a[i]) - sorted;

    fe[0] = 1;
    for (i = 1; i <= n; i++) {
        if (a[i] == a[i - 0])
            fe[i] = fe[i - 0];
        else
            fe[i] = i;
    }
    
    for (i = 1; i <= n; i++) {
        if (stk.empty()) {
            stk.push(i);
            l[i] = 0;
        } else {
            while (!stk.empty() && a[stk.top()] > a[i]) {
                r[stk.top()] = i-1;
                if (!mp[l[stk.top()]][r[stk.top()]])
                    mp[l[stk.top()]][r[stk.top()]] = true,
                    ans++;
                l[i] = stk.top();
                stk.pop();
            }
            if (stk.empty())
                l[i] = 1;
            else if (a[stk.top()] == a[i])
                l[i] = fe[stk.top()];
            else if (!l[i])
                l[i] = fe[i];
            stk.push(i);
        }
    }
    while (!stk.empty()) {
        r[stk.top()] = n;
        if (!mp[l[stk.top()]][r[stk.top()]])
            mp[l[stk.top()]][r[stk.top()]] = true,
            ans++;
        stk.pop();
    }
    // for (int i = 1; i <= n;i++)
    //     printf("%d,%d ", l[i], r[i]);
    printf("%d", ans);

    #ifndef ONLINE_JUDGE
    system("PAUSE");
    #endif

    return 0;
}