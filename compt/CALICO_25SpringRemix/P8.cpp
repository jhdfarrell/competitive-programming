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
using namespace std;
typedef long long ll;

inline void massert(const bool exp) {
    if (!exp) {
#ifndef ONLINE_JUDGE
        while (1);
#endif
        return;
    }
}

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

inline int binarySearchRt(int lt, int rt, function<bool(int)>&& check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

inline int binarySearchLt(int lt, int rt, function<bool(int)>&& check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) rt = mid - 1;
        else lt = mid + 1;
    }
    return rt + 1;
}

int pw10[9];

signed main() {
    // #ifdef ONLINE_JUDGE
    //     ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    // #endif

    pw10[0] = 1;
    for (int i = 1; i < 9; ++i)
        pw10[i] = pw10[i - 1] * 10;

    auto enlen = [](int x) {
        string rtn;
        rtn.resize(9);
        for (int i = 0; i < 9; ++i) {
            rtn[i] = x / pw10[9 - i - 1] % 10 + '0';
        }
        return rtn;
    };

    string opt;
    cin >> opt;
    if (opt == "START") {
        cout << "000000000";
    } else if (opt == "OBSERVE") {
        string code_str;
        cin >> code_str;
        int code = 0;
        for (int i = 0; i < 9; ++i) {
            code += (code_str[i] - '0') * pw10[9 - i - 1];
        }
        string brick;
        cin >> brick;

        int G = code / 236 / 236;
        int S = code / 236 % 236;
        int B = code % 236;
        if (brick == "G") {
            ++G;
        } else if (brick == "S") {
            ++S;
        } else {
            ++B;
        }

        cerr << G << ' ' << S << ' ' << B << '\n';

        cout << enlen(G * 236 * 236 + S * 236 + B);
    } else {
        string code_str;
        cin >> code_str;
        int code = 0;
        for (int i = 0; i < 9; ++i) {
            code += (code_str[i] - '0') * pw10[9 - i - 1];
        }

        int G = code / 236 / 236;
        int S = code / 236 % 236;
        int B = code % 236;
        G = -G;
        S = -S;
        B = -B;
        if (G >= S && S >= B) {
            cout << "GSB";
        } else if (G >= B && B >= S) {
            cout << "GBS";
        } else if (S >= G && G >= B) {
            cout << "SGB";
        } else if (S >= B && B >= G) {
            cout << "SBG";
        } else if (B >= G && G >= S) {
            cout << "BGS";
        } else {
            cout << "BSG";
        }
    }

    return 0;
}