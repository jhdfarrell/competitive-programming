#include <iostream>
#include <string>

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

constexpr int maxn = 100010;

class Unions {
private:
    int fa[maxn << 1];
public:
    inline void init(const int n) {
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
    int find(const int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }
    inline void merge(const int x, const int y) {
        fa[find(y)] = find(x);
    }
}unions, conn;

int n, m;

bool impossible = false;
inline void input() {
    int y, z;
    string x;
    
    cin >> n >> m;
    unions.init(n << 1);
    conn.init(n);

    while (m--) {
        cin >> x >> y >> z;
        if (x == "S") {
            if (unions.find(y) == unions.find(z + n) || unions.find(y + n) == unions.find(z)) {
                impossible = true;
                break;
            }
            unions.merge(y, z);
            unions.merge(y + n, z + n);
            conn.merge(y, z);
        } else {
            if (unions.find(y) == unions.find(z) || unions.find(y + n) == unions.find(z + n)) {
                impossible = true;
                break;
            }
            unions.merge(z, y + n);
            unions.merge(y, z + n);
            conn.merge(y, z);
        }
    }
}

inline void solve() {
    if (impossible) {
        cout << 0;
        return;
    }
    int cnt_union = 0;
    for (int i = 1; i <= n; ++i)
        if (conn.find(i) == i)
            ++cnt_union;
    cout << 1;
    for (int i = 0; i < cnt_union; ++i)
        cout << 0;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "revegetate.in";
    constexpr char *WRITE_FILE_NAME = "revegetate.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    solve();

    #ifndef TEST
    main();
    #endif

    return 0;
}