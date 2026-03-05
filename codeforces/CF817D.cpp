#include <iostream>
#define reg register

using namespace std;

typedef long long ll;

constexpr int maxn = 1000007;

int arr[maxn], min_lb[maxn], min_rb[maxn], max_lb[maxn], max_rb[maxn];
int top = 0, stk[maxn];

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
#endif

    reg int n;

    cin >> n;
    for (reg int i = 1; i <= n; ++i) {
        cin >> arr[i];
        for (; top && arr[i] > arr[stk[top]]; ) {
            max_rb[stk[top--]] = i - 1;
        }
        stk[++top] = i;
    }
    for (; top; ) {
        max_rb[stk[top--]] = n;
    }
    
    for (reg int i = n; i; --i) {
        for (; top && arr[i] >= arr[stk[top]]; ) {
            max_lb[stk[top--]] = i + 1;
        }
        stk[++top] = i;
    }
    for (; top; ) {
        max_lb[stk[top--]] = 1;
    }

    for (reg int i = 1; i <= n; ++i) {
        for (; top && arr[i] < arr[stk[top]]; ) {
            min_rb[stk[top--]] = i - 1;
        }
        stk[++top] = i;
    }
    for (; top; ) {
        min_rb[stk[top--]] = n;
    }

    for (reg int i = n; i; --i) {
        for (; top && arr[i] <= arr[stk[top]]; ) {
            min_lb[stk[top--]] = i + 1;
        }
        stk[++top] = i;
    }
    for (; top; ) {
        min_lb[stk[top--]] = 1;
    }

    reg ll ans = 0;
    for (reg int i = 1; i <= n; ++i) {
        // cout << ":1 " << i << ' ' << max_lb[i] << ' ' << max_rb[i] << ' ' << (i - max_lb[i] + 1) * (max_rb[i] - i + 1) * arr[i] << '\n';
        // cout << ":2 " << i << ' ' << min_lb[i] << ' ' << min_rb[i] << ' ' << (i - min_lb[i] + 1) * (min_rb[i] - i + 1) * arr[i] << '\n';
        ans += ll(i - max_lb[i] + 1) * ll(max_rb[i] - i + 1) * (ll)arr[i];
        ans -= ll(i - min_lb[i] + 1) * ll(min_rb[i] - i + 1) * (ll)arr[i];
    }

    cout << ans;

#ifndef ONLINE_JUDGE
    main();
#endif

    return 0;
}