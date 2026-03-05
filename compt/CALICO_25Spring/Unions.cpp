struct Unions {
    int fa[p_h], sz[p_h];
    void construct(int n) {
        for (int i = 1; i <= n; ++i)
            fa[i] = i, sz[i] = 1;
    }
    int find(int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }
    void merge(int x, int y) {
        int fx = find(x), fy = find(y);
        if (fx == fy)
            return;
        if (sz[fx] < sz[fy])
            swap(fx, fy);
        fa[fy] = fx;
    }
};