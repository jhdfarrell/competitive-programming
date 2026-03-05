#include <iostream>
#define reg register

#ifndef ONLINE_JUDGE
// #define DEBUG
#endif

using namespace std;

typedef long long ll;

constexpr int maxn = 262146;
constexpr int maxs = 7864322;

inline int binLen(int x) {
    reg int rtn;
    for (rtn = 0; x; ++rtn)
        x >>= 1;
    return rtn;
}

struct Node {
    ll v, c_l, c_r, mx;
    Node(ll v = 0, ll c_l = 0, ll c_r = 0, ll mx = 0) {
        this->v = v;
        this->c_l = c_l;
        this->c_r = c_r;
        this->mx = mx;
    }
};

struct DynamicArray {
    Node a[maxs];
    static int n;
    static int proj[maxn];
    inline static void init(int n) {
        DynamicArray::n = n;
        proj[0] = (1 << n) - 1;
        for (reg int i = 1; i <= 1 << n; ++i) {
            proj[i] = proj[i - 1] + (1 << n - binLen(i));
            proj[i - 1] -= (1 << n - binLen(i - 1)) - 1;
#ifdef DEBUG
            cout << proj[i - 1] << ' ';
#endif
        }
#ifdef DEBUG
        cout << '\n';
#endif
    }
    inline static int toInd(int f_d, int s_d) {
#ifdef DEBUG
        // cout << proj[f_d] + (1 << binLen(f_d)) * (s_d - 1) << '\n';
#endif
        return proj[f_d] + s_d - 1;
    }
    inline Node &operator()(int f_d, int s_d) {
        return a[DynamicArray::toInd(f_d, s_d)];
    }
    inline Node &find(int f_d, int s_d) {
        return a[DynamicArray::toInd(f_d, s_d)];
    }
    inline void calc(ll ans[]) {
        reg int ln, re_top, i, p, tmp, lln = 1 << DynamicArray::n;
        reg Node l, r;
        reg int bef = 0;
        for (reg int s = 0; s < lln; ++s) {
            ln = 1 << DynamicArray::n - binLen(s);
            if (s) {
                re_top = s & (1 << binLen(s) - 1) - 1;
#ifdef DEBUG
                cout << s << ' ' << re_top << ' ' << ln << '\n';
#endif
                for (i = 1; i <= ln; ++i) {
                    r = this->find(re_top, i - 1 << 1 | 1);
                    l = this->find(re_top, i << 1);
#ifdef DEBUG
                    cout << " :l " << (i - 1 << 1 | 1) << ' ' << l.v << ' ' << l.c_l << ' ' << l.c_r << ' ' << l.mx << '\n';
#endif
#ifdef DEBUG
                    cout << " :r " << (i << 1) << ' ' << r.v << ' ' << r.c_l << ' ' << r.c_r << ' ' << r.mx << '\n';
#endif
                    this->find(s, i) = Node(l.v + r.v, max(l.c_l, l.v + r.c_l), max(r.c_r, r.v + l.c_r), max(max(l.mx, r.mx), l.c_r + r.c_l));
#ifdef DEBUG
                    cout << " :c " << i << ' ' << this->find(s, i).v << ' ' << this->find(s, i).c_l << ' ' << this->find(s, i).c_r << ' ' << this->find(s, i).mx << '\n';
#endif
                }
            }
            if (binLen(s + 1) > bef + 1) {
                tmp = 1 << bef;
                for (p = 0; p < tmp; ++p) {
                    ln = 1 << n - bef - 1;
                    for (i = 1; i <= ln; ++i) {
                        l = this->find(p, i - 1 << 1 | 1);
                        r = this->find(p, i << 1);
#ifdef DEBUG
                        cout << " :fl " << p << ' ' << l.v << ' ' << l.c_l << ' ' << l.c_r << ' ' << l.mx << '\n';
#endif
#ifdef DEBUG
                        cout << " :fr " << p << ' ' << r.v << ' ' << r.c_l << ' ' << r.c_r << ' ' << r.mx << '\n';
#endif
                        this->find(p, i) = Node(l.v + r.v, max(l.c_l, l.v + r.c_l), max(r.c_r, r.v + l.c_r), max(max(l.mx, r.mx), l.c_r + r.c_l));
#ifdef DEBUG
                        cout << " :fc " << p << ' ' << this->find(p, i).v << ' ' << this->find(p, i).c_l << ' ' << this->find(p, i).c_r << ' ' << this->find(p, i).mx << '\n';
#endif
                    }
                }
                ++bef;
            }
        }
        for (p = 0; p < lln; ++p) {
            ans[p] = this->find(p, 1).mx;
        }
    }
};

int DynamicArray::n, DynamicArray::proj[maxn];
DynamicArray serv;
ll ans[maxn];

inline int read() {
    int rtn = 0, np = 1;
    char c;
    for (c = getchar(); c < '0' || c > '9'; c = getchar())
        if (c == '-')
            np = -1;
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = rtn * 10 + c - 48;
    return rtn * np;
}

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cout.tie(0);
#endif
    
    reg int n, q, tmp;
    n = read();
    DynamicArray::init(n);
    for (reg int i = 1; i <= 1 << n; ++i) {
        tmp = read();
        serv(0, i) = Node(tmp, tmp, tmp, tmp);
    }
    serv.calc(ans);

    q = read();
    reg int curq = 0;
    for (; q--; ) {
        tmp = read();
        curq ^= 1 << tmp;
        cout << max(0LL, ans[curq]) << '\n';
    }

#ifndef ONLINE_JUDGE
    while (1);
#endif
}