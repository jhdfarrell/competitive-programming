#include <iostream>
#include <cstdio>
#include <string>
#include <cstring>
#include <vector>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 26;

bool reach[maxn][maxn];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, m;
    while (true) {
        cin >> n >> m;
        if (!n && !m) break;
        vector<string> lines(m, string("   "));
        for (int i = 0; i < m; ++i)
            cin >> lines[i];
        auto floyd = [&lines, &n](int m) {
            memset(reach, 0, sizeof(reach));
            for (int i = 0; i < m; ++i)
                reach[lines[i][0] - 'A'][lines[i][2] - 'A'] = true;
            for (int k = 0; k < n; ++k)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        reach[i][j] = (reach[i][j] || reach[i][k] && reach[k][j]);
            int anstype = 0;
            for (int i = 0; i < n && anstype != 1; ++i)
                for (int j = i + 1; j < n && anstype != 1; ++j)
                    if (reach[i][j] && reach[j][i])
                        anstype = 1;
            for (int i = 0; i < n && anstype != 1; ++i)
                if (reach[i][i])
                    anstype = 1;
            if (!anstype)
                for (int i = 0; i < n && anstype != 2; ++i)
                    for (int j = i + 1; j < n && anstype != 2; ++j)
                        if (!reach[i][j] && !reach[j][i])
                            anstype = 2;
            return anstype;
        };
        int lt = 1, rt = m - 1, mid;
        while (lt <= rt) {
            mid = lt + rt >> 1;
            if (floyd(mid) == 2)
                lt = mid + 1;
            else rt = mid - 1;
        }
        const int final_ans = floyd(++rt);
        if (final_ans == 0) {
            cout << "Sorted sequence determined after " << rt << " relations: ";
            vector<int> arr(n);
            for (int i = 0; i < n; ++i) {
                int cnt = 0;
                for (int j = 0; j < n; ++j)
                    if (reach[j][i])
                        ++cnt;
                arr[cnt] = i;
            }
            for (int i = 0; i < n; ++i)
                cout << char('A' + arr[i]);
            cout << ".\n";
        } else if (final_ans == 1) {
            cout << "Inconsistency found after " << rt << " relations.\n";
        } else cout << "Sorted sequence cannot be determined.\n";
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}