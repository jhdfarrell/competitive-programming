/*
i love nfls!!!!!!!
-by huidong jin 25824
*/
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

// #define ONLINE_JUDGE

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}
inline int mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

void read(int& x) {
    x = 0;
    char c = getchar();
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        x = x * 10 + c - '0',
        c = getchar();
}

constexpr int maxn = 100010;

struct Order {
    string type;
    int param;
} orders[maxn];
int D[256];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        string str;
        cin >> str;
        orders[i].type = str;
        if (str != "NOP" && str != "HALT") {
            int param;
            cin >> param;
            orders[i].param = param;
        }
    }

    string break_label = "none";

    int A = 0, PC = 0, cnt_loop = 0;
    while (true) {
        const string type = orders[PC].type;
        const int param = orders[PC].param;
        bool PC_moved = false;
        ++cnt_loop;
        if (cnt_loop > 10000000) {
            break_label = "TIMEOUT";
            --cnt_loop;
            break;
        }
        if (type == "LOAD") {
            A = D[param];
        } else if (type == "STORE") {
            D[param] = A;
        } else if (type == "ADD") {
            A += D[param];
        } else if (type == "SUB") {
            A -= D[param];
        } else if (type == "MUL") {
            A *= D[param];
        } else if (type == "MOV") {
            A = param;
        } else if (type == "JMP") {
            PC = param;
            PC_moved = true;
        } else if (type == "JZ") {
            if (A == 0)
                PC = param,
                PC_moved = true;
        } else if (type == "JNZ") {
            if (A != 0)
                PC = param,
                PC_moved = true;
        } else if (type == "NOP") {
            // i love nfls
        } else if (type == "HALT") {
            break_label = "HALT";
            break;
        }
        if (!PC_moved)
            ++PC;
        if (PC < 0 || PC >= n) {
            break_label = "CRASH";
            // --cnt_loop;
            break;
        }
    }

    cout << break_label << '\n' << A << '\n' << cnt_loop << '\n';

    return 0;
}