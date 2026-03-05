#include <cstdio>

constexpr int maxn = 200010;

class Heap {
private:
    int ed = 0, tree[maxn] = {};
    bool (*cmp)(int, int);
public:
    Heap(bool (*cmp)(int, int)) {
        this->cmp = cmp;
    }
    inline void swap(int a, int b) {
        tree[a] ^= tree[b];
        tree[b] ^= tree[a];
        tree[a] ^= tree[b];
    }
    void pushup(int x) {
        int f = x >> 1;
        if (f && cmp(tree[x], tree[f])) {
            swap(f, x);
            pushup(f);
        }
    }
    void pushdown(int x) {
        int lx = x << 1, rx = x << 1 | 1, mx = 0;
        if (lx <= ed)
            mx = lx;
        else return;
        if (rx <= ed && cmp(tree[rx], tree[lx]))
            mx = rx;
        if (cmp(tree[mx], tree[x])) {
            swap(x, mx);
            pushdown(mx);
        }
    }
    inline void add(int x) {
        tree[++ed] = x;
        pushup(ed);
    }
    inline int top() {
        return tree[1];
    }
    inline void pop() {
        swap(1, ed);
        --ed;
        pushdown(1);
    }
    inline int size() {
        return ed;
    }
};

inline bool cmpLess(const int aa, const int bb) {
    return aa < bb;
}
inline bool cmpGreater(const int aa, const int bb) {
    return aa > bb;
}

int arr[maxn];
Heap mn(cmpLess);
Heap mx(cmpGreater);

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &arr[i]);
    for (int i = 1, tmp, cur = 1; i <= m; ++i) {
        scanf("%d", &tmp);
        for (; cur <= tmp; ++cur)
            mn.add(arr[cur]);
        for (; mx.size() < i; )
            mx.add(mn.top()), mn.pop();
        for (; mn.size() && mn.top() < mx.top(); ) {
            int tmp1 = mn.top(), tmp2 = mx.top();
            mn.pop(), mx.pop();
            mn.add(tmp2), mx.add(tmp1);
        }
        printf("%d\n", mx.top());
    }
    
#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}