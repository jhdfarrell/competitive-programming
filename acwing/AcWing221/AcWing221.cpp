#include <iostream>
#include <algorithm>
#include <cmath>
#include <unordered_map>

using namespace std;

constexpr int maxsqrtn = 65536 + 10;

int factors[maxsqrtn], eulers[maxsqrtn], pr[maxsqrtn >> 1];
unordered_map<int, int> hs;

inline void factorize(int n, int &n_factors) {
    n_factors = 0;
    const int sqrtn = sqrt(n);
    for (int i = 1; i <= sqrtn; ++i) {
        if (!(n % i)) {
            factors[++n_factors] = i;
            if (i * i != n)
                factors[++n_factors] = n / i;
        }
    }
    sort(factors + 1, factors + n_factors + 1);
    for (int i = 1; i <= n_factors; ++i)
        hs[factors[i]] = i;
}

inline void linearEuler(int n, int n_factors, int &n_pr) {
    n_pr = 0;
    eulers[1] = 1;
    for (int i = 2; i <= n_factors; ++i) {
        if (!eulers[i]) {
            eulers[i] = factors[i] - 1;
            pr[++n_pr] = i;
        }
        long long tmp = factors[i] * (long long)factors[pr[1]];
        for (int j = 1; j <= n_pr && tmp <= n; ++j) {
            const int ord = hs[tmp];
            if (!ord)
                continue;
            if (!(factors[i] % factors[pr[j]])) {
                eulers[ord] = eulers[i] * factors[pr[j]];
                break;
            }
            eulers[ord] = eulers[i] * eulers[pr[j]];
            tmp = factors[i] * (long long)factors[pr[j + 1]];
        }
    }
}

#ifndef ONLINE_JUDGE
inline void printArr(int arr[], int n) {
    for (int i = 1; i <= n; ++i)cout << arr[i] << ' ';
    cout << endl;
}
#endif

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
#endif
    
    int n, n_factors, n_pr;
    
    cin >> n;
    
    factorize(n, n_factors);
    linearEuler(n, n_factors, n_pr);
    // printArr(factors, n_factors);
    // printArr(eulers, n_factors);
    // printArr(pr, n_pr);

    long long ans = 0;
    for (int i = 1; i <= n_factors; ++i) {
        int ord = hs[n / factors[i]];
        ans += factors[i] * (long long)eulers[ord];
        // cout << factors[i] << ' ' << ord << ' ' << ans << endl;
    }
    
    cout << ans;

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}