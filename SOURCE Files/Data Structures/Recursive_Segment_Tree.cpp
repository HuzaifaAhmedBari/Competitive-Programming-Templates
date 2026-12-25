struct Node {
	long long val = 0;

	Node() {}
	Node(long long v) : val(v) {}

	// Change according to the required segment operation
	static Node merge(const Node& a, const Node& b) {
		return Node(a.val + b.val);
	}
};

struct SegmentTree {
	int n;
	vector<Node> tree;
	vector<long long> arr, lazy;
	vector<bool> has_lazy;

	SegmentTree(const vector<long long>& input) {
		arr = input;
		n = arr.size();
		tree.assign(4 * n, Node());
		lazy.assign(4 * n, 0);
		has_lazy.assign(4 * n, false);
		build(1, 0, n - 1);
	}

	void build(int idx, int l, int r) {
		if(l==r) {
			tree[idx] = Node(arr[l]);
			return;
		}
		int mid = l + (r - l) / 2;
		build(2 * idx, l, mid);
		build(2 * idx + 1, mid + 1, r);
		tree[idx] = Node::merge(tree[2 * idx], tree[2 * idx + 1]);
	}

	void apply(int idx, int l, int r, long long val) {
		// ----- Set operation -----
		tree[idx] = Node((r - l + 1LL) * val);
		if(l!=r) {
			lazy[idx] = val;
			has_lazy[idx] = true;
		}

		// ----- Add operation -----
		// tree[idx].val += (r - l + 1LL) * val;
		// if(l!=r) {
		// 	lazy[idx] += val;
		// 	has_lazy[idx] = true;
		// }

		// For other merge operations, change the tree update:
		// len = r - l + 1
		//
		// Merge     Range Set             Range Add
		// Sum       len * val             tree[idx].val += len * val
		// Min       val                   tree[idx].val += val
		// Max       val                   tree[idx].val += val
		// GCD       abs(val)              -
		// LCM       abs(val)              -
		// XOR       len%2 ? val : 0       -
		// AND       val                   -
		// OR        val                   -
		// Product   val raised to len     -
	}

	void push(int idx, int l, int r) {
		if(not has_lazy[idx] or l==r) return;
		int mid = l + (r - l) / 2;
		apply(2 * idx, l, mid, lazy[idx]);
		apply(2 * idx + 1, mid + 1, r, lazy[idx]);
		lazy[idx] = 0;
		has_lazy[idx] = false;
	}

	void update_range(int ql, int qr, long long val, int idx, int l, int r) {
		if(qr<l or r<ql) return;
		if(ql<=l and r<=qr) {
			apply(idx, l, r, val);
			return;
		}
		push(idx, l, r);
		int mid = l + (r - l) / 2;
		update_range(ql, qr, val, 2 * idx, l, mid);
		update_range(ql, qr, val, 2 * idx + 1, mid + 1, r);
		tree[idx] = Node::merge(tree[2 * idx], tree[2 * idx + 1]);
	}

	void update_point(int pos, long long val, int idx, int l, int r) {
		if(l==r) {
			tree[idx] = Node(val);
			return;
		}
		push(idx, l, r);
		int mid = l + (r - l) / 2;
		if(pos<=mid)
			update_point(pos, val, 2 * idx, l, mid);
		else
			update_point(pos, val, 2 * idx + 1, mid + 1, r);
		tree[idx] = Node::merge(tree[2 * idx], tree[2 * idx + 1]);
	}

	Node query(int ql, int qr, int idx, int l, int r) {
		if(qr<l or r<ql) return Node();
		if(ql<=l and r<=qr) return tree[idx];
		push(idx, l, r);
		int mid = l + (r - l) / 2;
		return Node::merge(
			query(ql, qr, 2 * idx, l, mid),
			query(ql, qr, 2 * idx + 1, mid + 1, r)
		);
	}

	// Range assignment or addition [l,r]
	void update(int l, int r, long long val) {
		update_range(l, r, val, 1, 0, n - 1);
	}

	// Point assignment
	void update(int pos, long long val) {
		update_point(pos, val, 1, 0, n - 1);
	}

	// Range query [l,r]
	long long query(int l, int r) {
		return query(l, r, 1, 0, n - 1).val;
	}
};