#include <iostream>
#include <string>
#include <cstring>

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

constexpr int MAXN = 30, MAXM = 100007, EXT = 10;

int N, M, Q, str[MAXM + EXT][MAXN + EXT], tmp[MAXN + EXT];

int readInt() {
    char c;
    int rtn = 0;
    do c = getchar();
    while (c < '0' || c > '9');
    do rtn = (rtn << 3) + (rtn << 1) + c - '0', c = getchar();
    while (c >= '0' && c <= '9');
    return rtn;
}
void readStr(string &str) {
    str.clear();
    char c;
    do c = getchar();
    while (c != '0' && c != '1' && c != '?');
    do str += c, c = getchar();
    while (c == '0' || c == '1' || c == '?');
}
int trans[4] = { 0b01, 0b10, 0b11, 0b00 };
ll encode(const int x[]) {
    ll rtn = 0;
    for (int i = 1; i <= N; ++i)
        rtn = rtn << 2 | (trans[x[i]]);
    return rtn;
}

#define TX (nodes[x])
#define LC (nodes[x<<1])
#define RC (nodes[x<<1|1])
class SegmentTree {
private:
    int l[(MAXM << 2) + EXT], r[(MAXM << 2) + EXT];
    ll nodes[(MAXM << 2) + EXT];
    ll codeSum(const ll A, const ll B) {
        return A & B;
    }
    void pushup(const int x) {
        TX = codeSum(LC, RC);
    }
public:
    void build(const int x, const int L, const int R) {
        l[x] = L, r[x] = R;
        if (L == R) {
            TX = encode(str[L]);
        } else {
            const int mid = L + R >> 1;
            build(x << 1, L, mid), build(x << 1 | 1, mid + 1, R);
            TX = codeSum(LC, RC);
        }
    }
    void add(const int x, const int pos, const int edit[]) {
        if (l[x] == r[x]) {
            TX = encode(edit);
        } else {
            if (r[x << 1] >= pos) add(x << 1, pos, edit);
            else if (l[x << 1 | 1] <= pos) add(x << 1 | 1, pos, edit);
            else { cout << "error1\n"; while (true); };
            pushup(x);
        }
    }
    void query(const int x, const int L, const int R, ll &ans) {
        if (L <= l[x] && r[x] <= R) {
            ans = codeSum(ans, TX);
        } else {
            if (r[x << 1] >= L)
                query(x << 1, L, R, ans);
            if (l[x << 1 | 1] <= R)
                query(x << 1 | 1, L, R, ans);
        }
    }
}trees;

void input() {
    string inp;
    N = readInt(), M = readInt(), Q = readInt();
    for (int i = 1; i <= M; ++i) {
        readStr(inp);
        for (int j = 0; j < N; ++j)
            str[i][j + 1] = (inp[j] == '?' ? 2 : inp[j] - '0');
    }
    trees.build(1, 1, M);
}

void queries() {
    string inp;
    int opt, l, r, pos, final_out = 0;
    while (Q--) {
        opt = readInt();
        if (opt == 1) {
            pos = readInt(), readStr(inp);
            
            for (int i = 0; i < N; ++i)
                tmp[i + 1] = (inp[i] == '?' ? 2 : inp[i] - '0');
            trees.add(1, pos, tmp);
        } else {
            l = readInt(), r = readInt();
            
            ll tmp_conv; memset(&tmp_conv, 0b11111111, sizeof(tmp_conv));
            trees.query(1, l, r, tmp_conv);
            
            int out = 1;
            for (int i = 1; i <= N; ++i)
                out = ((tmp_conv & 0b11) == 0b00 ? 0 : ((tmp_conv & 0b11) == 0b11 ? out << 1 : out)), tmp_conv >>= 2;
            
            if (debug) cout << out << '\n';
            final_out ^= out;
        }
    }
    cout << final_out << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input(); queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}