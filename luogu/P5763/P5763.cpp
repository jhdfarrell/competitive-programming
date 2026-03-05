#include <cstdio>
#include <vector>
#include <queue>
#define reg register
#define rev (&pieces[maxn-1])

using namespace std;

typedef unsigned long long ull;

constexpr int maxn = 10010;
constexpr ull inf = 0x7fffffff;

struct Piece {
    ull l, r, fn;
    Piece *lst, *nxt;
};

Piece pieces[maxn];
std::queue<Piece> wait;
std::priority_queue<ull, std::vector<ull>, std::greater<ull>> hp;

inline int read() {
    reg int rtn = 0;
    reg char c;
    for (c = getchar(); c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = (rtn << 3) + (rtn << 1) + c - 48;
    return rtn;
}

inline void judgeFinish(ull cur) {
    for (reg Piece *pt = pieces + 1; pt != rev; pt = pt->nxt) {
        if (pt->fn <= cur) {
            if (pt->lst->fn == inf && pt->nxt->fn == inf) {
                pt->lst->nxt = pt->nxt->nxt;
                if (pt->nxt->nxt != nullptr)
                    pt->nxt->nxt->lst = pt->lst;
                pt->lst->r = pt->nxt->r;
            } else if (pt->lst->fn == inf) {
                pt->lst->nxt = pt->nxt;
                pt->lst->r = pt->r;
                pt->nxt->lst = pt->lst;
            } else if (pt->nxt->fn == inf) {
                pt->r = pt->nxt->r;
                if (pt->nxt->nxt != nullptr)
                    pt->nxt->nxt->lst = pt;
                pt->nxt = pt->nxt->nxt;
                pt->fn = inf;
            } else pt->fn = inf;
        }
    }
}
inline bool tryIn(Piece *f, ull cur, int *cnt) {
    for (reg Piece *pt = pieces + 1; pt != rev; pt = pt->nxt) {
        if (pt->fn == inf) {
            if (pt->r - pt->l + 1 > f->r) {
                pieces[++*cnt] = Piece({ pt->l + f->r, pt->r, inf, pt, pt->nxt });
                pt->r = pt->l + f->r - 1;
                pt->fn = cur + f->fn;
                pt->nxt->lst = &pieces[*cnt];
                pt->nxt = &pieces[*cnt];
                hp.push(pt->fn);
                return 1;
            } else if (pt->r - pt->l + 1 == f->r) {
                pt->fn = cur + f->fn;
                hp.push(pt->fn);
                return 1;
            }
        }
    }
    return 0;
}
inline void tryOutqueue(ull cur, int *cnt) {
    for (; !wait.empty(); ) {
        if (tryIn(&wait.front(), cur, cnt)) {
            wait.pop();
        } else return;
    }
}

signed main() {
    reg int n, ans2 = 0, cnt;
    reg ull tmp;

    n = read();
    pieces[1] = Piece({ 0, ull(n - 1), inf, pieces, rev }), cnt = 1;
    reg ull t;
    reg Piece p;
    p.nxt = rev;
    for (; 1; ) {
        t = read();
        for (; !hp.empty() && (tmp = hp.top()) <= t; hp.pop()) {
            judgeFinish(tmp);
            tryOutqueue(tmp, &cnt);
        }
        
        p.l = 0, p.r = read(), p.fn = read();
        if (!t && !p.r && !p.fn) {
            break;
        }
        if (!tryIn(&p, t, &cnt)) {
            wait.push(p);
            ++ans2;
        }
#ifndef ONLINE_JUDGE
#ifndef DEBUG
        for (reg Piece *i = pieces + 1; i != rev; i = i->nxt) {
            printf("%d %d %d\n", i->l, i->r, i->fn);
        }
#endif
#endif
    }
    for (; !hp.empty(); hp.pop()) {
        judgeFinish(t = hp.top());
        tryOutqueue(t, &cnt);

#ifndef ONLINE_JUDGE
#ifndef DEBUG
        printf("%llu\n", t);
        for (reg Piece *i = pieces + 1; i != rev; i = i->nxt) {
            printf("%d %d %llu\n", i->l, i->r, i->fn);
        }
#endif
#endif
    }
    printf("%llu\n%d", t, ans2);
    
#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}