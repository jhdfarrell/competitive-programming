// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define veci vector<int>

int gen(int l, int r) {
    return rand() % (r - l + 1) + l;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    srand(time(NULL));

    int cnt_oper = 5000;
    vector<char> opers;
    opers.push_back(' ');
    for (int i = 0; i < cnt_oper + 1; ++i) {
        cout << gen(1, 99999);
        int oper = gen(0, 20);
        if (i + 1 < cnt_oper + 1) {
            if (oper == 0)
                // cout << '+';
                opers.push_back('+');
            else if (oper == 1)
                // cout << '-';
                opers.push_back('-');
            else
                // cout << '*';
                opers.push_back('*');
            cout << opers.back();
        }
    }
    cout << '\n';

    int q = gen(1, 1000);
    cout << q << '\n';
    for (int i = 1; i <= q; ++i) {
        int k = gen(1, cnt_oper);
        for (int p = 0; p < 40; ++p) {
            if (opers[k] == '*')
                break;
            k = gen(1, cnt_oper);
        }
        opers[k] = '+';
        int c_id = gen(0, 10);
        char c = (c_id <= 5 ? '+' : (c_id <= 10 ? '-' : '*'));

        cout << k << ' ' << c << '\n';
    }

    return 0;
}