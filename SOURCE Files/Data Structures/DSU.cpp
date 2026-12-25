struct DSU {
    int n, components, mx;
    vector<int> parent; // Negative component size at roots

    // Initialize n independent components (1-based)
    DSU(int n) : n(n), components(n), mx(n>0 ? 1 : 0),
        parent(n + 1, -1) {}

    // Return representative with path compression
    int find(int x) {
        if(parent[x]<0)
            return x;
        return parent[x] = find(parent[x]);
    }

    // Merge two components using union by size
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if(a==b)
            return false;

        if(parent[a]>parent[b])
            swap(a, b);

        parent[a] += parent[b];
        parent[b] = a;
        components--;
        mx = max(mx, -parent[a]);
        return true;
    }

    // Check if two elements belong to the same component
    bool connected(int a, int b) {
        return find(a)==find(b);
    }

    // Return size of the component containing x
    int getSize(int x) {
        return -parent[find(x)];
    }

    // Return size of the largest component
    int largestComponent() const {
        return mx;
    }

    // Return all components with their members
    vector<vector<int>> getGroups() {
        vector<int> id(n + 1, -1);
        vector<vector<int>> groups;
        groups.reserve(components);

        for(int i = 1; i<=n; i++) {
            int r = find(i);
            if(id[r]==-1) {
                id[r] = groups.size();
                groups.emplace_back();
                groups.back().reserve(-parent[r]);
            }
            groups[id[r]].push_back(i);
        }
        return groups;
    }
};