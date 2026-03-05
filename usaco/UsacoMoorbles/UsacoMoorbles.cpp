#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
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
// #define int ll
constexpr int maxm = 300010;
constexpr int inf = 0x3fffffff;

bool best[maxm];
int N, M, K;
int mn[maxm][2], mx[maxm][2], req[maxm], cst[maxm];

void input() {
    int val;
    cin >> N >> M >> K;
    req[M] = 1;
    for (int i = 1; i <= M; ++i) {
        mn[i][0] = mn[i][1] = inf, mx[i][0] = mx[i][1] = -inf;
        for (int j = 1; j <= K; ++j) {
            cin >> val;
            const bool parity = (val & 1);
            mn[i][parity] = min(val, mn[i][parity]);
            mx[i][parity] = max(val, mx[i][parity]);
        }
    }
    for (int i = M; i; --i) {
        if (mn[i][0] == inf)
            cst[i] = -mn[i][1], best[i] = 1;
        else if (mn[i][1] == inf)
            cst[i] = -mn[i][0], best[i] = 0;
        else if (mx[i][0] < mx[i][1])
            cst[i] = mx[i][0], best[i] = 1;
        else cst[i] = mx[i][1], best[i] = 0;
        req[i - 1] = max(req[i] + cst[i], 1);
    }
}

int outputs[maxm];
bool solve() {
    if (N < req[0])
        return false;
    for (int i = 1; i <= M; ++i) {
        if (best[i]) {
            const int new_N = N - mx[i][1];
            if (new_N < req[i]) {
                N -= cst[i];
                if (N < req[i])
                    // return false;
                    while (true);
                outputs[i] = 1;
            } else {
                N = new_N;
                outputs[i] = 0;
            }
        } else {
            N -= cst[i];
            if (N < req[i])
                // return false;
                while (true);
            outputs[i] = 0;
        }
    }
    return true;
}

void output() {
    for (int i = 1; i < M; ++i)
        cout << (outputs[i] ? "Odd" : "Even") << ' ';
    cout << (outputs[M] ? "Odd" : "Even") << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int T;
    cin >> T;
    while (T--) {
        input();
        if (solve())
            output();
        else cout << "-1\n";
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}