#include <iostream>
using namespace std;

typedef long long ll;

constexpr bool local = false;
constexpr bool fio = true;

constexpr int maxn = 505;
constexpr ll mod = 1000000007;

int n, K;
char str[maxn];

bool make_bracket[maxn][maxn], make_stars[maxn][maxn];
int prestars[maxn], preunknows[maxn], dp[maxn][maxn][3];

void preprocess() {
    for (int i = 1; i <= n; ++i) {
        prestars[i] = prestars[i - 1] + (str[i] == '*');
        preunknows[i] = preunknows[i - 1] + (str[i] == '?');
    }
    for (int l = 1; l <= n; ++l)
        for (int r = l; r <= n; ++r)
            if (str[l] != '(' && str[l] != '?' || str[r] != ')' && str[r] != '?')
                make_bracket[l][r] = false;
            else make_bracket[l][r] = true;
    for (int l = 1; l <= n; ++l)
        for (int r = l; r <= n; ++r)
            if (preunknows[r] - preunknows[l - 1] + prestars[r] - prestars[l - 1] != r - l + 1)
                make_stars[l][r] = false;
            else make_stars[l][r] = true;
}

// int solve(const int l, const int r, const int free) {
//     if (vis[l][r][free]) return dp[l][r][free];
//     vis[l][r][free] = true;

//     if (l == r) return dp[l][r][free] = 0;

//     int rtn = 0;
//     // ()
//     if (l == r - 1)
//         rtn = (rtn + (ll)make_bracket[l][r]) % mod;
//     // (k*)
//     else if (r - l - 1 <= K && make_stars[l + 1][r - 1])
//         rtn = (rtn + (ll)make_bracket[l][r]) % mod;
//     // AB
//     if (free < 2)
//         for (int k = l; k < r; ++k) {
//             const int lft = solve(l, k, 2);
//             if (lft) rtn = (rtn + (ll)lft * solve(k + 1, r, 1)) % mod;
//         }
//     // ASB
//     if (!free) {
//         // for (int i = l + 1; i + 1 < r; ++i) {
//         //     for (int j = i; j + 1 < r && j < i + K; ++j)
//         //         if (make_stars(i, j))
//         //             rtn = (rtn + (ll)solve(l, i - 1, false, true) * solve(j + 1, r, true, true)) % mod;
//         // }
//         int sum = 0;
//         for (int i = l, j = l; i < r - 1; ++i) {
//             sum = (sum + (vis[l][i][1] ? dp[l][i][1] : solve(l, i, 1))) % mod;
//             // if (str[i + 1] != '*' && str[i + 1] != '?')
//             //     sum = 0, j = i + 1;
//             while (i - j + 1 > K || !make_stars[j + 1][i + 1] && j <= i) {
//                 sum = ((sum - (vis[l][j][1] ? dp[l][j][1] : solve(l, j, 1))) % mod + mod) % mod;
//                 ++j;
//             }
//             if (sum) rtn = (rtn + (ll)sum * (vis[i + 2][r][0] ? dp[i + 2][r][0] : solve(i + 2, r, 0))) % mod;
//         }
//     }
//     // (A)
//     if (l != r - 1 && make_bracket[l][r])
//         rtn = (rtn + solve(l + 1, r - 1, 0)) % mod;
//     // (SA)
//     if (r >= l + 3 && make_bracket[l][r])
//         for (int k = l + 1; k + 1 < r && l + K >= k; ++k)
//             if (make_stars[l + 1][k])
//                 rtn = (rtn + solve(k + 1, r - 1, 0)) % mod;
//             else break;
//     // (AS)
//     if (r >= l + 3 && make_bracket[l][r])
//         for (int k = r - 2; k > l && r - k - 1 <= K; --k)
//             if (make_stars[k + 1][r - 1])
//                 rtn = (rtn + solve(l + 1, k, 0)) % mod;
//             else break;
//     return dp[l][r][free] = rtn % mod;
// }

int main() {
    if (!local) {
        ios::sync_with_stdio(0);
        cin.tie(0), cout.tie(0);
    }
    if (local && fio) {
        freopen("bracket/bracket4.in", "r", stdin);
        freopen("bracket/my.out", "w", stdout);
    }
    
    cin >> n >> K;
    cin >> str + 1;
    preprocess();
    // for (int l = 1; l <= n; ++l) {
    //     for (int r = l; r <= n; ++r) {
    //         cout << l << ',' << r << ' ' << solve(l, r, true, true) << '\n';
    //     }
    // }
    for (int ln = 1; ln <= n; ++ln) {
        for (int l = 1; l <= n; ++l) {
            for (int free = 0; free < 3; ++free) {
                const int r = l + ln - 1;
                if (r > n) break;
                
                if (l == r) {
                    dp[l][r][free] = 0;
                    continue;
                }
                
                int rtn = 0;
                // ()
                if (l == r - 1)
                    rtn = (rtn + (ll)make_bracket[l][r]) % mod;
                // (k*)
                else if (r - l - 1 <= K && make_stars[l + 1][r - 1])
                    rtn = (rtn + (ll)make_bracket[l][r]) % mod;
                // AB
                if (free < 2)
                    for (int k = l; k < r; ++k) {
                        const int lft = dp[l][k][2];
                        if (lft) rtn = (rtn + (ll)lft * dp[k + 1][r][1]) % mod;
                    }
                // ASB
                if (!free) {
                    // for (int i = l + 1; i + 1 < r; ++i) {
                    //     for (int j = i; j + 1 < r && j < i + K; ++j)
                    //         if (make_stars(i, j))
                    //             rtn = (rtn + (ll)solve(l, i - 1, false, true) * solve(j + 1, r, true, true)) % mod;
                    // }
                    int sum = 0;
                    for (int i = l, j = l; i < r - 1; ++i) {
                        sum = (sum + dp[l][i][1]) % mod;
                        // if (str[i + 1] != '*' && str[i + 1] != '?')
                        //     sum = 0, j = i + 1;
                        while (i - j + 1 > K || !make_stars[j + 1][i + 1] && j <= i) {
                            sum = ((sum - dp[l][j][1]) % mod + mod) % mod;
                            ++j;
                        }
                        if (sum) rtn = (rtn + (ll)sum * dp[i + 2][r][0]) % mod;
                    }
                }
                // (A)
                if (l != r - 1 && make_bracket[l][r])
                    rtn = (rtn + dp[l + 1][r - 1][0]) % mod;
                // (SA)
                if (r >= l + 3 && make_bracket[l][r])
                    for (int k = l + 1; k + 1 < r && l + K >= k; ++k)
                        if (make_stars[l + 1][k])
                            rtn = (rtn + dp[k + 1][r - 1][0]) % mod;
                        else break;
                // (AS)
                if (r >= l + 3 && make_bracket[l][r])
                    for (int k = r - 2; k > l && r - k - 1 <= K; --k)
                        if (make_stars[k + 1][r - 1])
                            rtn = (rtn + dp[l + 1][k][0]) % mod;
                        else break;
                dp[l][r][free] = rtn % mod;
            }
        }
    }
    cout << dp[1][n][0] % mod;
    
    if (local && !fio)
        while (true);
    return 0;
}