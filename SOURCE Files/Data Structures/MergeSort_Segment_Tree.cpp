struct MergeSortTree {
    struct Node {
        vector<long long> vals;
        vector<int> left;
    };

    int n;
    vector<long long> arr, vals;
    vector<Node> tree;

    MergeSortTree(const vector<long long>& input) {
        arr = input;
        n = arr.size();
        tree.resize(4 * n);
        build(1, 0, n - 1);

        // Sorted distinct values for kth queries
        vals = tree[1].vals;
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
    }

    void build(int idx, int l, int r) {
        if(l==r) {
            tree[idx].vals = {arr[l]};
            return;
        }
        int mid = l + (r - l) / 2;
        build(2 * idx, l, mid);
        build(2 * idx + 1, mid + 1, r);

        const vector<long long>& a = tree[2 * idx].vals;
        const vector<long long>& b = tree[2 * idx + 1].vals;
        Node& u = tree[idx];

        int sz = a.size() + b.size();
        u.vals.resize(sz);
        u.left.resize(sz + 1, 0);

        int i = 0, j = 0;
        for(int k = 0; k<sz; k++) {
            if(i<a.size() and (j==b.size() or a[i]<=b[j]))
                u.vals[k] = a[i++];
            else
                u.vals[k] = b[j++];
            u.left[k + 1] = i;
        }
    }

    // Fractional cascading query with two propagated positions
    template<typename Eval, typename Merge>
    long long query(int ql, int qr, int idx, int l, int r,
        int lo, int hi, const Eval& eval,
        const Merge& combine, long long identity) const {
        if(qr<l or r<ql) return identity;
        if(ql<=l and r<=qr) return eval(tree[idx].vals, lo, hi);

        int mid = l + (r - l) / 2;
        int leftLo = tree[idx].left[lo];
        int leftHi = tree[idx].left[hi];
        return combine(
            query(ql, qr, 2 * idx, l, mid,
                leftLo, leftHi, eval, combine, identity),
            query(ql, qr, 2 * idx + 1, mid + 1, r,
                lo - leftLo, hi - leftHi, eval, combine, identity)
        );
    }

    // Lower bound position in root
    int rootLower(long long x) const {
        const vector<long long>& v = tree[1].vals;
        return lower_bound(v.begin(), v.end(), x) - v.begin();
    }

    // Upper bound position in root
    int rootUpper(long long x) const {
        const vector<long long>& v = tree[1].vals;
        return upper_bound(v.begin(), v.end(), x) - v.begin();
    }

    // Count elements between two root positions [lo,hi)
    long long count(int l, int r, int lo, int hi) const {
        return query(l, r, lo, hi,
            [](const vector<long long>&, int a, int b) {
                return b - a;
            }, plus<long long>(), 0);
    }

    // Smallest element at or after a propagated position
    long long nextValue(int l, int r, int pos) const {
        return query(l, r, pos, pos,
            [](const vector<long long>& v, int p, int) {
                return p==v.size() ? LLONG_MAX : v[p];
            }, [](long long a, long long b) {
                return min(a, b);
            }, LLONG_MAX);
    }

    // Largest element before a propagated position
    long long prevValue(int l, int r, int pos) const {
        return query(l, r, pos, pos,
            [](const vector<long long>& v, int p, int) {
                return p==0 ? LLONG_MIN : v[p - 1];
            }, [](long long a, long long b) {
                return max(a, b);
            }, LLONG_MIN);
    }

    // Public query functions

    // Generic fractional cascading query wrapper
    template<typename Eval, typename Merge>
    long long query(int l, int r, int lo, int hi,
        const Eval& eval, const Merge& combine, long long identity) const {
        return query(l, r, 1, 0, n - 1,
            lo, hi, eval, combine, identity);
    }

    // Count elements < x in [l,r]
    long long countLess(int l, int r, long long x) const {
        return count(l, r, 0, rootLower(x));
    }

    // Count elements <= x in [l,r]
    long long countLessEqual(int l, int r, long long x) const {
        return count(l, r, 0, rootUpper(x));
    }

    // Count elements > x in [l,r]
    long long countGreater(int l, int r, long long x) const {
        return r - l + 1LL - countLessEqual(l, r, x);
    }

    // Count elements >= x in [l,r]
    long long countGreaterEqual(int l, int r, long long x) const {
        return r - l + 1LL - countLess(l, r, x);
    }

    // Count elements == x in [l,r]
    long long countEqual(int l, int r, long long x) const {
        return countRange(l, r, x, x);
    }

    // Count elements in value range [lo,hi] in [l,r]
    long long countRange(int l, int r, long long lo, long long hi) const {
        if(lo>hi) return 0;
        return count(l, r, rootLower(lo), rootUpper(hi));
    }

    // Smallest element >= x in [l,r]
    long long lowerBound(int l, int r, long long x) const {
        return nextValue(l, r, rootLower(x));
    }

    // Smallest element > x in [l,r]
    long long upperBound(int l, int r, long long x) const {
        return nextValue(l, r, rootUpper(x));
    }

    // Largest element < x in [l,r]
    long long predecessor(int l, int r, long long x) const {
        return prevValue(l, r, rootLower(x));
    }

    // kth smallest element, k is 1-based in [l,r]
    long long kth(int l, int r, int k) const {
        if(k<=0 or k>r - l + 1) return LLONG_MAX;
        int lo = 0, hi = vals.size() - 1;
        while(lo<hi) {
            int mid = lo + (hi - lo) / 2;
            if(countLessEqual(l, r, vals[mid])>=k)
                hi = mid;
            else
                lo = mid + 1;
        }
        return vals[lo];
    }

    // kth largest element, k is 1-based in [l,r]
    long long kthLargest(int l, int r, int k) const {
        if(k<=0 or k>r - l + 1) return LLONG_MAX;
        return kth(l, r, r - l + 2 - k);
    }
};