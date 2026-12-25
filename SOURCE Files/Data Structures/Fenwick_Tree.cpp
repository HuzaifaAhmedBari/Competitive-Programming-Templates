struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int n = 0) {
        init(n);
    }

        void init(int n_) {
        n = n_;
        bit.assign(n + 1, 0);
    }

    // add delta at index i (0-based)
    void update(int i, long long delta) {
        for (++i; i <= n; i += i & -i)
            bit[i] += delta;
    }

    // prefix sum [0..i]
    long long query(int i) {
        long long s = 0;
        for (++i; i > 0; i -= i & -i)
            s += bit[i];
        return s;
    }

    // sum in [l..r]
    long long rangeQuery(int l, int r) {
        if (l > r) return 0;
        return query(r) - (l ? query(l - 1) : 0);
    }

    // Return smallest index with prefix sum >= k
    // Requires non-negative frequencies, n>0 and k>0
    int kth(long long k) const {
        int pos = 0;
        for(int i = 1<<(31 - __builtin_clz(n)); i>0; i >>= 1) {
            if(i<=n - pos and bit[pos + i]<k) {
                k -= bit[pos + i];
                pos += i;
            }
        }
        return pos==n ? -1 : pos;
    }
};