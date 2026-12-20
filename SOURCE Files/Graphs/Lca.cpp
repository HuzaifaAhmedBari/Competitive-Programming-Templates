struct LCA {
    ll n, LOG;
    vll g, p;  // Original tree, binary lifting table
    vl d, sz;  // Depth and subtree size of each vertex

    LCA(const vll& adj) {
        n = adj.size();
        g = adj;

        LOG = 1;
        while ((1LL << LOG) <= n)
            LOG++;

        d.assign(n, 0);
        sz.assign(n, 0);
        p.assign(n, vl(LOG));
    }

    void dfs(ll u, ll f) {
        d[u] = (u == f ? 0 : d[f] + 1);
        p[u][0] = f;
        sz[u] = 1;

        // Precompute binary lifting ancestors
        fori(1, LOG)
            p[u][i] = p[p[u][i - 1]][i - 1];

        // Calculate subtree sizes
        for (ll v : g[u])
            if (v != f) {
                dfs(v, u);
                sz[u] += sz[v];
            }
    }

    // Root the tree at u and preprocess
    void dfs(ll u) {
        dfs(u, u);
    }

    // Lowest common ancestor of u and v
    ll lca(ll u, ll v) {
        if (d[u] < d[v])
            swap(u, v);

        // Bring both vertices to the same depth
        forr(LOG - 1, 0)
            if (d[p[u][r]] >= d[v])
                u = p[u][r];

        if (u == v)
            return u;

        // Lift both vertices until just below their LCA
        forr(LOG - 1, 0)
            if (p[u][r] != p[v][r]) {
                u = p[u][r];
                v = p[v][r];
            }

        return p[u][0];
    }

    // Kth ancestor of u (0th ancestor is u itself)
    ll kth(ll u, ll k) {
        if (k < 0 || k > d[u])
            return -1;

        fori(0, LOG)
            if (k >> i & 1)
                u = p[u][i];

        return u;
    }

    // Distance between u and v in edges
    ll dist(ll u, ll v) {
        return d[u] + d[v] - 2 * d[lca(u, v)];
    }

    // Vertex k edges from u towards v
    ll go(ll u, ll v, ll k) {
        ll l = lca(u, v);
        ll D = d[u] + d[v] - 2 * d[l];

        if (k < 0 || k > D)
            return -1;

        if (k <= d[u] - d[l])
            return kth(u, k);

        return kth(v, D - k);
    }
};

// ==================== Usage Example ====================

#if 0
int main() {
    ll n;
    cin>>n;
    vll adj(n);

    fori(0,n-1) {
        ll u, v;
        cin>>u>>v;
        u--; v--;  // Zero-based indexing
        adj[u].pb(v);
        adj[v].pb(u);
    }
    LCA tree(adj);
    // Root the tree at vertex 0
    tree.dfs(0);

    ll u, v, k;
    cin>>u>>v>>k;
    u--; v--;

    // Lowest common ancestor of u and v
    cout<<tree.lca(u, v); nl;

    // Kth ancestor of u
    cout<<tree.kth(u, k); nl;

    // Distance between u and v
    cout<<tree.dist(u, v); nl;

    // Vertex k edges from u towards v
    cout<<tree.go(u, v, k); nl;

    // Depth of u
    cout<<tree.d[u]; nl;

    // Subtree size of u (including itself)
    cout<<tree.sz[u]; nl;

    // Immediate parent of u
    cout<<tree.p[u][0]; nl;
}
#endif