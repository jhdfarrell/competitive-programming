#include <iostream>
#include <cstdio>
#include <string>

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

constexpr int maxn = 110;

string str, dp[maxn][maxn];

void appnum(const int n, string &inp) {
    if (n < 10) inp += n + '0';
    else appnum(n / 10, inp), inp += n % 10 + '0';
}

bool bracketed(const string &str) {
    const auto first_bracket = str.find('(');
    if (first_bracket >= str.length())
        return false;
    for (int i = 0; str[i] != '('; ++i)
        if (str[i] < '0' || str[i] > '9')
            return false;
    int layers = 1;
    for (int i = first_bracket + 1; i < str.length() - 1; ++i)
        if (str[i] == '(')
            ++layers;
        else if (str[i] == ')')
            if (!--layers)
                return false;
    return true;
}

bool combine(const string &a, const string &b, string &comb) {
    if (a.length() <= 2 && b.length() <= 4) {
        if (b == a + a)
            comb = "3(" + a + ")";
        else if (b == a + a + a)
            comb = "4(" + a + ")";
        else if (b == a + a + a + a)
            comb = "5(" + a + ")";
        else return false;
        return true;
    }
    
    int al, ar, bl, br, na, nb;
    if (bracketed(a)) {
        al = a.find('(') + 1, ar = a.length() - 2, na = 0;
        for (int i = 0; a[i] != '('; ++i)
            na = (na << 3) + (na << 1) + a[i] - '0';
    } else al = 0, ar = a.length() - 1, na = 1;
    
    if (bracketed(b)) {
        bl = b.find('('), br = b.length() - 2, nb = 0;
        for (int i = 0; b[i] != '('; ++i)
            nb = (nb << 3) + (nb << 1) + b[i] - '0';
    } else bl = 0, br = b.length() - 1, nb = 1;

    if (a.substr(al, ar - al + 1) == b.substr(bl, br - bl + 1)) {
        comb.clear();
        appnum(na + nb, comb);
        comb += "(" + a.substr(al, ar - al + 1) + ")";
        return true;
    }
    return false;
}

string &solve(const int l, const int r) {
    if (!dp[l][r].empty()) return dp[l][r];
    if (l == r) return dp[l][r] = str[l];

    string comb;
    dp[l][r] = str.substr(l, r - l + 1);
    for (int i = l; i < r; ++i) {
        if (solve(l, i).length() + solve(i + 1, r).length() < dp[l][r].length())
            dp[l][r] = solve(l, i) + solve(i + 1, r);
        if (combine(solve(l, i), solve(i + 1, r), comb) && comb.length() <= dp[l][r].length())
            dp[l][r] = comb;
    }
    return dp[l][r];
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> str;
    cout << solve(0, str.length() - 1);
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}