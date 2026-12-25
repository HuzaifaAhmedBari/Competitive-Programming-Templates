struct Trie {
	struct Node {
		int next[26] = {};
		int count = 0, endCount = 0, distinct = 0;
	};

	int size = 0, distinctSize = 0;
	vector<Node> t;

	Trie() {
		t.emplace_back();
	}

	// Return node index of string, -1 if absent
	int find(const string& s) const {
		int u = 0;
		for(char c : s) {
			int idx = c - 'a';
			if(t[u].next[idx]==0) return -1;
			u = t[u].next[idx];
			if(t[u].count==0) return -1;
		}
		return u;
	}

	// Public functions

	// Insert word
	void insert(const string& word) {
		bool fresh = countWord(word)==0;
		size++;
		distinctSize += fresh;

		int u = 0;
		t[u].count++;
		t[u].distinct += fresh;
		for(char c : word) {
			int idx = c - 'a';
			if(t[u].next[idx]==0) {
				t[u].next[idx] = t.size();
				t.emplace_back();
			}
			u = t[u].next[idx];
			t[u].count++;
			t[u].distinct += fresh;
		}
		t[u].endCount++;
	}

	// Erase one occurrence of word
	bool erase(const string& word) {
		int cnt = countWord(word);
		if(cnt==0) return false;

		bool last = cnt==1;
		size--;
		distinctSize -= last;

		int u = 0;
		t[u].count--;
		t[u].distinct -= last;
		for(char c : word) {
			u = t[u].next[c - 'a'];
			t[u].count--;
			t[u].distinct -= last;
		}
		t[u].endCount--;
		return true;
	}

	// Search full word
	bool search(const string& word) const {
		return countWord(word)>0;
	}
    
	// Count exact occurrences of word
	int countWord(const string& word) const {
        int u = find(word);
		return u==-1 ? 0 : t[u].endCount;
	}
    
    // Check if prefix exists
    bool startsWith(const string& prefix) const {
        return countPrefix(prefix)>0;
    }

    // Count words with given prefix
    int countPrefix(const string& prefix) const {
        int u = find(prefix);
        return u==-1 ? 0 : t[u].count;
    }
    
	// Count distinct words with given prefix
	int countDistinctPrefix(const string& prefix) const {
		int u = find(prefix);
		return u==-1 ? 0 : t[u].distinct;
	}

	// Longest prefix of s shared by any stored word
	string longestPrefix(const string& s) const {
		int u = 0, len = 0;
		for(char c : s) {
			int v = t[u].next[c - 'a'];
			if(v==0 or t[v].count==0) break;
			u = v;
			len++;
		}
		return s.substr(0, len);
	}

	// kth lexicographically smallest word, k is 1-based
	string kth(int k) const {
		if(k<=0 or k>size) return "";

		string ans;
		int u = 0;
		while(true) {
			if(k<=t[u].endCount) return ans;
			k -= t[u].endCount;

			for(int i = 0; i<26; i++) {
				int v = t[u].next[i];
				if(v==0) continue;
				if(k>t[v].count) {
					k -= t[v].count;
				} else {
					ans.push_back('a' + i);
					u = v;
					break;
				}
			}
		}
	}
};