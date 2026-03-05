#include <iostream>
#include <cmath>

using namespace std;

constexpr int maxn = 10000007;

bool mark[maxn];
int pr[maxn >> 2];
long long pre_eulers[maxn];

void generateEulers(int n, int &cnt_pr) {
    cnt_pr = 0;
    pre_eulers[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!mark[i]) {
            pr[++cnt_pr] = i;
            pre_eulers[i] = i - 1;
        }
        for (int j = 1, tmp = i << 1; j <= cnt_pr && tmp <= n; ++j) {
            mark[tmp] = 1;
            if (!(i % pr[j])) {
                pre_eulers[tmp] = pre_eulers[i] * pr[j];
                break;
            }
            pre_eulers[tmp] = pre_eulers[i] * pre_eulers[pr[j]];
            tmp = pr[j + 1] * i;
        }
    }
}

inline void doPreSum(int n) {
    for (int i = 2; i <= n; ++i)
        pre_eulers[i] += pre_eulers[i - 1];
}

#ifndef ONLINE_JUDGE
inline void printArr(int arr[], int n) {
    for (int i = 1; i <= n; ++i)
        cout << arr[i] << ' ';
    cout << '\n';
}
#endif

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
#endif

    int n, cnt_pr;

    cin >> n;
    
    generateEulers(n, cnt_pr);
    doPreSum(n);
    
    long long ans = 0;
    for (int i = 1; i <= cnt_pr && pr[i] <= n; ++i) {
        ans += (pre_eulers[n / pr[i]] << 1) - 1;
        // cout << pr[i] << ' ' << ans << endl;
    }
    
    cout << ans;

#ifndef ONLINE_JUDGE
    while (1);
#endif

    return 0;
}