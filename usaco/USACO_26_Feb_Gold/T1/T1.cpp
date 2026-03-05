#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <stack>
#include <functional>
#include <queue>
using namespace std;

#define ONLINE_JUDGE

#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
// #define int ll

int mabs(int x) {
    return x >= 0 ? x : -x;
}

struct TreeArr {
    vector<int> arr;
    int n;

    void init(int n) {
        arr.resize(n, 0);
        this->n = n;
        for (int i = 0; i < n; ++i)
            arr[i] = 0;
    }

    constexpr int lowbit(int x) {
        return x & -x;
    }

    void add(int i, int d) {
        for (int x = i; x < n; x += lowbit(x))
            arr[x] += d;
    }

    int ask(int x) {
        int rtn = 0;
        for (int i = x; i; i -= lowbit(i))
            rtn += arr[i];
        return rtn;
    }
} tree;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> p(n, 0);
        for (int i = 0; i < n; ++i) {
            cin >> p[i];
            --p[i];
        }

        auto mod = [&n](int x) {
            return (x % n + n) % n;
        };

        vector<ll> diff(n + 1, 0LL), diff_i(n + 1, 0LL), f(n + 1, 0LL);

        for (int i = 0; i < n; ++i) {
            if (i <= p[i]) {
                const int d_turn = p[i] - i;

                diff[0] += p[i] - i, diff[d_turn] -= p[i] - i;
                diff_i[0] -= 1, diff_i[d_turn] += 1;

                diff_i[d_turn] += 1, diff_i[n - i] -= 1;
                diff[d_turn] -= d_turn, diff[n - i] += d_turn;

                diff[n - i] += (n - i) + p[i];
                diff_i[n - i] -= 1;
            } else {
                diff[0] += i - p[i], diff[n - i] -= i - p[i];
                diff_i[0] += 1, diff_i[n - i] -= 1;

                const int d_turn = n - i + p[i];

                diff_i[n - i] -= 1, diff_i[d_turn] += 1;
                diff[n - i] += (n - i) + p[i], diff[d_turn] -= (n - i) + p[i];

                diff_i[d_turn] += 1;
                diff[d_turn] -= d_turn;
            }

            // for (int d = 1; d < n; ++d) {
            //     diff[d] += diff[d - 1];
            //     diff_i[d] += diff_i[d - 1];
            // }
            // for (int d = 0; d < n; ++d) {
            //     f[d] = diff[d] + diff_i[d] * d;
            // }

            // continue;
        }

        // #ifndef ONLINE_JUDGE
        //         vector<ll> g(n + 1, 0LL);
        //         for (int d = 0; d < n; ++d) {
        //             g[d] = 0LL;
        //             for (int i = 0; i < n; ++i) {
        //                 g[d] += mabs(i - p[mod(i - d)]);
        //             }
        //         }
        // #endif

        for (int d = 1; d < n; ++d) {
            diff[d] += diff[d - 1];
            diff_i[d] += diff_i[d - 1];
        }
        for (int d = 0; d < n; ++d) {
            f[d] = diff[d] + diff_i[d] * d;
        }

        ll rev = 0LL;
        tree.init(n * 2);
        for (int i = n - 1; i >= 0; --i) {
            rev += tree.ask(p[i]);
            tree.add(p[i] + 1, 1);
        }

        vector<int> ans;

        for (int d = 0, e = n - 1; d < n; ++d, --e) {
            if (rev <= f[d] / 2) {
                ans.push_back(d);
            }

            rev += p[e] - (n - p[e] - 1);
        }

        if (ans.empty()) {
            cout << "0\n\n";
            continue;
        }

        cout << ans.size() << '\n';
        for (int i = 0; i < ans.size() - 1; ++i)
            cout << ans[i] << ' ';
        cout << ans[ans.size() - 1] << '\n';
    }

    return 0;
}
