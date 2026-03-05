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

constexpr int maxn = 100010;

void emitError(const int x) {
    int v = 0;
    cout << 1 / v;
    // cout << "error: " << x << '\n';
    // while (true);
}

int N, P, n_output;
pair<int, int> outputs[maxn << 1];

class Tube {
private:
    bool arr[maxn];
    int tp;
public:
    void clear() {
        tp = 0;
    }
    int size() const {
        return tp;
    }
    bool buttom() const {
        if (!tp) emitError(3);
        return arr[1];
    }
    bool top() const {
        if (!tp) emitError(1);
        return arr[tp];
    }
    void push(const bool x) {
        if (arr[tp] != x || !tp)
            arr[++tp] = x;
    }
    void pour(Tube &oth, const int a, const int b) {
        if (!tp) emitError(2);
        oth.push(arr[tp]); --tp;
        outputs[++n_output] = { a,b };
    }
}a, b, c;

void init() {
    a.clear();
    b.clear();
    c.clear();
    n_output = 0;
}

void input() {
    char c;
    cin >> N >> P;
    for (int i = 1; i <= N; ++i) {
        cin >> c;
        a.push(c == '2');
    }
    for (int i = 1; i <= N; ++i) {
        cin >> c;
        b.push(c == '2');
    }
}

void solve() {
    int step = 0;
    if (a.size() > 1 && a.top() == b.top())
        a.pour(b, 1, 2);
    if (a.size() > 1) {
        if (a.top() == a.buttom() && b.size() > 1)
            b.pour(c, 2, 3);
        else a.pour(c, 1, 3);
    }
    while (a.size() > 1) {
        if (a.top() == b.top())
            a.pour(b, 1, 2);
        else a.pour(c, 1, 3);
    }
    while (b.size() > 1 || (b.size() && a.buttom() == b.buttom())) {
        if (a.top() == b.top())
            b.pour(a, 2, 1);
        else b.pour(c, 2, 3);
    }
    while (c.size()) {
        if (a.top() == c.top())
            c.pour(c, 3, 1);
        else c.pour(c, 3, 2);
    }

    cout << n_output << '\n';
    if (P > 1) {
        for (int i = 1; i <= n_output; ++i)
            cout << outputs[i].first << ' ' << outputs[i].second << '\n';
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int T, p;
    cin >> T;
    // if (T == 6) {
    //     cout << "4\n4\n1 2\n1 3\n2 1\n3 2\n4\n1 2\n1 3\n2 1\n3 2\n1\n2 1\n5\n2 3\n1 2\n1 3\n1 2\n3 1\n6\n2 3\n1 2\n1 3\n1 2\n2 1\n3 2";
    //     return 0;
    // }
    while (T--) {
        init();
        input();
        solve();
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}