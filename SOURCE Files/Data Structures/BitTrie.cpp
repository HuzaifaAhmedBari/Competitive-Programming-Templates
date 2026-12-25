struct BitTrie {
	struct Node {
		int next[2] = {-1, -1};
		int cnt = 0, distinct = 0;
	};

	vector<Node> t;
	int BITS;
	long long mask = 0;

	// BITS = highest bit index (inclusive)
	BitTrie(int BITS = 30) : t(1), BITS(BITS) {}

	// Return total number of elements, including duplicates
	int size() const {
		return t[0].cnt;
	}

	// Return number of distinct elements
	int distinctSize() const {
		return t[0].distinct;
	}

	// Check if trie is empty
	bool empty() const {
		return size()==0;
	}

	// Reset the trie and lazy XOR mask
	void clear() {
		t.assign(1, Node());
		mask = 0;
	}

	// Return number of occurrences of x
	int count(long long x) const {
		x ^= mask;
		int u = 0;
		for(int i = BITS; i>=0; i--) {
			u = t[u].next[(x>>i) & 1];
			if(u==-1)
				return 0;
		}
		return t[u].cnt;
	}

	// Check if x exists
	bool contains(long long x) const {
		return count(x)>0;
	}

	// Insert one occurrence of x
	void insert(long long x) {
		bool fresh = not contains(x);
		x ^= mask;
		int u = 0;
		t[u].cnt++;
		t[u].distinct += fresh;

		for(int i = BITS; i>=0; i--) {
			int b = (x>>i) & 1;
			if(t[u].next[b]==-1) {
				t[u].next[b] = t.size();
				t.emplace_back();
			}
			u = t[u].next[b];
			t[u].cnt++;
			t[u].distinct += fresh;
		}
	}

	// Remove one occurrence of x if it exists
	void remove(long long x) {
		int c = count(x);
		if(c==0)
			return;

		x ^= mask;
		int u = 0;
		t[u].cnt--;
		t[u].distinct -= (c==1);

		for(int i = BITS; i>=0; i--) {
			u = t[u].next[(x>>i) & 1];
			t[u].cnt--;
			t[u].distinct -= (c==1);
		}
	}

	// Remove all occurrences of x
	void eraseAll(long long x) {
		int c = count(x);
		if(c==0)
			return;

		x ^= mask;
		int u = 0;
		t[u].cnt -= c;
		t[u].distinct--;

		for(int i = BITS; i>=0; i--) {
			u = t[u].next[(x>>i) & 1];
			t[u].cnt -= c;
			t[u].distinct--;
		}
	}

	// Return kth smallest XOR with x (1-based)
	long long kthXor(long long x, int k) const {
		if(k<1 or k>size())
			return -1;

		x ^= mask;
		int u = 0;
		long long ans = 0;
		for(int i = BITS; i>=0; i--) {
			int b = (x>>i) & 1;
			int v = t[u].next[b];
			int c = v==-1 ? 0 : t[v].cnt;

			if(k<=c) {
				u = v;
			} else {
				k -= c;
				u = t[u].next[1 - b];
				ans |= 1LL<<i;
			}
		}
		return ans;
	}

	// Return kth smallest number (1-based)
	long long kth(int k) const {
		return kthXor(0, k);
	}

	// Return kth largest element (1-based)
	long long kthLargest(int k) const {
		if(k<1 or k>size())
			return -1;
		return kth(size() - k + 1);
	}

	// Return kth smallest distinct element (1-based)
	long long kthDistinct(int k) const {
		if(k<1 or k>distinctSize())
			return -1;

		int u = 0;
		long long ans = 0;
		for(int i = BITS; i>=0; i--) {
			int b = (mask>>i) & 1;
			int v = t[u].next[b];
			int c = v==-1 ? 0 : t[v].distinct;

			if(k<=c) {
				u = v;
			} else {
				k -= c;
				u = t[u].next[1 - b];
				ans |= 1LL<<i;
			}
		}
		return ans;
	}

	// Return minimum XOR with x
	long long minXor(long long x) const {
		return kthXor(x, 1);
	}

	// Return maximum XOR with x
	long long maxXor(long long x) const {
		return kthXor(x, size());
	}

	// Return stored element producing minimum XOR with x
	long long minXorElement(long long x) const {
		return empty() ? -1 : (minXor(x) ^ x);
	}

	// Return stored element producing maximum XOR with x
	long long maxXorElement(long long x) const {
		return empty() ? -1 : (maxXor(x) ^ x);
	}

	// Return smallest stored number
	long long min() const {
		return minXor(0);
	}

	// Return largest stored number
	long long max() const {
		return maxXor(0);
	}

	// Count numbers satisfying (num ^ x)<k
	int countXorLess(long long x, unsigned long long k) const {
		if(k>=(1ULL<<(BITS + 1)))
			return size();

		x ^= mask;
		int u = 0, ans = 0;
		for(int i = BITS; i>=0 and u!=-1; i--) {
			int b = (x>>i) & 1;
			if((k>>i) & 1) {
				int v = t[u].next[b];
				if(v!=-1)
					ans += t[v].cnt;
				u = t[u].next[1 - b];
			} else {
				u = t[u].next[b];
			}
		}
		return ans;
	}

	// Count numbers satisfying l<=(num ^ x)<=r
	int countXorRange(long long x, long long l, long long r) const {
		if(l>r or r<0)
			return 0;

		return countXorLess(x, (unsigned long long)r + 1)
			- (l<=0 ? 0 : countXorLess(x, l));
	}

	// Count numbers strictly smaller than x
	int countLess(long long x) const {
		return x<=0 ? 0 : countXorLess(0, x);
	}

	// Count numbers strictly greater than x
	int countGreater(long long x) const {
		if(x<0)
			return size();

		return size() - countXorLess(0, (unsigned long long)x + 1);
	}

	// Count numbers in inclusive range [l, r]
	int countRange(long long l, long long r) const {
		return countXorRange(0, l, r);
	}

	// Count distinct elements strictly smaller than x
	int countDistinctLess(long long x) const {
		if(x<=0)
			return 0;
		if((unsigned long long)x>=(1ULL<<(BITS + 1)))
			return distinctSize();

		int u = 0, ans = 0;
		for(int i = BITS; i>=0 and u!=-1; i--) {
			int b = (mask>>i) & 1;
			if((x>>i) & 1) {
				int v = t[u].next[b];
				if(v!=-1)
					ans += t[v].distinct;
				u = t[u].next[1 - b];
			} else {
				u = t[u].next[b];
			}
		}
		return ans;
	}

	// Return smallest element greater than or equal to x
	long long lowerBound(long long x) const {
		int c = countLess(x);
		return c==size() ? -1 : kth(c + 1);
	}

	// Return smallest element strictly greater than x
	long long upperBound(long long x) const {
		int c = size() - countGreater(x);
		return c==size() ? -1 : kth(c + 1);
	}

	// Return largest element strictly smaller than x
	long long predecessor(long long x) const {
		return kth(countLess(x));
	}

	// Return smallest element strictly greater than x
	long long successor(long long x) const {
		return upperBound(x);
	}

	// Count elements sharing the highest len bits of x
	int countPrefix(long long x, int len) const {
		if(len<0 or len>BITS + 1)
			return 0;

		x ^= mask;
		int u = 0;
		for(int i = BITS; i>BITS - len; i--) {
			u = t[u].next[(x>>i) & 1];
			if(u==-1)
				return 0;
		}
		return t[u].cnt;
	}

	// XOR every stored number with x
	void xorAll(long long x) {
		mask ^= x;
	}

	// Return smallest missing non-negative integer
	unsigned long long mex() const {
		if((unsigned long long)t[0].distinct==(1ULL<<(BITS + 1)))
			return 1ULL<<(BITS + 1);

		int u = 0;
		unsigned long long ans = 0;
		for(int i = BITS; i>=0 and u!=-1; i--) {
			int b = (mask>>i) & 1;
			int v = t[u].next[b];

			if(v!=-1 and (unsigned long long)t[v].distinct==(1ULL<<i)) {
				ans |= 1ULL<<i;
				u = t[u].next[1 - b];
			} else {
				u = v;
			}
		}
		return ans;
	}

	// Return kth missing non-negative integer (1-based)
	unsigned long long kthMissing(unsigned long long k) const {
		if(k==0)
			return ULLONG_MAX;

		unsigned long long limit = 1ULL<<(BITS + 1);
		unsigned long long missing = limit - distinctSize();

		if(k>missing) {
			if(k - 1>ULLONG_MAX - distinctSize())
				return ULLONG_MAX;
			return k - 1 + distinctSize();
		}

		int u = 0;
		unsigned long long ans = 0;
		for(int i = BITS; i>=0; i--) {
			int b = (mask>>i) & 1;
			int v = u==-1 ? -1 : t[u].next[b];
			unsigned long long c = v==-1 ? 0 : t[v].distinct;
			unsigned long long m = (1ULL<<i) - c;

			if(k<=m) {
				u = v;
			} else {
				k -= m;
				u = u==-1 ? -1 : t[u].next[1 - b];
				ans |= 1ULL<<i;
			}
		}
		return ans;
	}
};
/*
BitTrie Reference (B = BITS + 1)

Initialization:
	BitTrie trie;              // Default BITS = 30
	BitTrie trie(b);           // Highest bit index = b

Basic:
	size()                     // Total elements
	distinctSize()             // Unique elements
	empty()                    // Check if empty
	clear()                    // Reset trie
	count(x)                   // Frequency of x
	contains(x)                // Check existence

Modification:
	insert(x)                  // Insert one occurrence
	remove(x)                  // Remove one occurrence
	eraseAll(x)                // Remove all occurrences
	xorAll(x)                  // XOR all elements with x

Order Statistics:
	kth(k)                     // kth smallest element
	kthLargest(k)              // kth largest element
	kthDistinct(k)             // kth smallest unique element
	kthXor(x, k)               // kth smallest XOR with x

Minimum / Maximum:
	min()                      // Minimum element
	max()                      // Maximum element
	minXor(x)                  // Minimum XOR value
	maxXor(x)                  // Maximum XOR value
	minXorElement(x)           // Element producing minimum XOR
	maxXorElement(x)           // Element producing maximum XOR

Counting:
	countLess(x)               // Elements < x
	countGreater(x)            // Elements > x
	countRange(l, r)           // Elements in [l, r]
	countDistinctLess(x)       // Unique elements < x
	countXorLess(x, k)         // Elements satisfying (num ^ x)<k
	countXorRange(x, l, r)     // Elements satisfying l<=(num ^ x)<=r
	countPrefix(x, len)        // Elements sharing highest len bits

Bounds:
	lowerBound(x)              // Smallest element >= x
	upperBound(x)              // Smallest element > x
	predecessor(x)             // Largest element < x
	successor(x)               // Smallest element > x

Missing Elements:
	mex()                      // Smallest missing non-negative integer
	kthMissing(k)              // kth missing non-negative integer

Notes:
	- All kth queries are 1-based.
	- Invalid element queries return -1.
	- BITS must be in [0, 62].
	- kthMissing returns ULLONG_MAX on invalid k or overflow.
	- All operations O(B) unless specified below.
	- size, distinctSize, empty, xorAll: O(1).
	- insert: amortized O(B).
	- countPrefix: O(len).
	- clear: O(N) upper bound.
*/