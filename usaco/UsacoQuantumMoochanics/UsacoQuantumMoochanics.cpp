#include <iostream>
#include <queue>
#include <list>
#include <cstring>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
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

constexpr int maxn = 200010;

bool del[maxn];
int n, v[maxn];
ll p[maxn], ans[maxn];

list<int> particles;
list<int>::iterator id_to_lst[maxn];

struct QNode {
    int l, r;
    ll ed;
    constexpr bool operator<(const QNode &oth) const {
        return ed > oth.ed;
    }
};
priority_queue<QNode> que;

constexpr ll ceilDivide(const ll a, const ll b) {
    return (a + b - 1) / b;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T;

    cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 1; i <= n; ++i) {
            cin >> p[i];
            particles.push_back(i);
            id_to_lst[i] = --particles.end();
        }
        for (int i = 1; i <= n; ++i) {
            cin >> v[i];
            if (i > 1 && i & 1)
                que.push({ i - 1, i, ceilDivide(p[i] - p[i - 1], v[i] + v[i - 1]) << 1 });
            else if (i > 1)
                que.push({ i - 1, i, (ceilDivide(p[i] - p[i - 1], v[i] + v[i - 1]) << 1) - 1 });
        }
        while (!particles.empty() && !que.empty()) {
            const QNode tp = que.top(); que.pop();
            if (del[tp.l] || del[tp.r])
                continue;
            if (tp.l != particles.front() && tp.r != particles.back()) {
                const int nl = *prev(id_to_lst[tp.l]), nr = *next(id_to_lst[tp.r]);
                if (nr & 1) que.push({ nl, nr, ceilDivide(p[nr] - p[nl], v[nl] + v[nr]) << 1 });
                else que.push({ nl, nr, (ceilDivide(p[nr] - p[nl], v[nl] + v[nr]) << 1) - 1 });
            }
            ans[tp.l] = ans[tp.r] = tp.ed;
            particles.erase(id_to_lst[tp.l]);
            if (tp.r != particles.back())
                particles.erase(id_to_lst[tp.r]);
            else particles.pop_back();
            del[tp.l] = del[tp.r] = true;
        }
        for (int i = 1; i < n; ++i)
            cout << ans[i] << ' ';
        cout << ans[n] << '\n';
        if (T) {
            while (!que.empty()) que.pop();
            for (int i = 1; i <= n; ++i)
                p[i] = v[i] = ans[i] = del[i] = 0;
            particles.clear();
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}