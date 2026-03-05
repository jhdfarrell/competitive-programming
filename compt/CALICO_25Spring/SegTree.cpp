struct SegTree {
#define tx nodes[x]
#define lc nodes[x<<1]
#define rc nodes[x<<1|1]
    struct Node {
        int l, r;
    } nodes[p_h];
    void pushup(int x) {

    }
    void pushdown(int x) {

    }
    void construct(int x, int L, int R) {
        if (L == R) {
            tx = { L, R };
            return;
        }
        const int mid = L + R >> 1;
        construct(x << 1, L, mid);
        construct(x << 1 | 1, mid + 1, R);
        pushup(x);
    }
};