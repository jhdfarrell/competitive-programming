struct TreeArr {
    int tree_arr[p_h];
    constexpr int lowbit(int x) { return x & -x; }
    void add(int idx, int x) {
        for (; idx < p_h; idx += lowbit(idx))
            tree_arr[idx] += x;
    }
    int query(int idx) {
        int sum = 0;
        for (; idx; idx -= lowbit(idx))
            sum += tree_arr[idx];
        return sum;
    }
};