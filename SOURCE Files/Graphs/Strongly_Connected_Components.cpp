//Maqsad Nahi Bhoolna
#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
template <typename T>
using min_heap = priority_queue<T, vector<T>, greater<T>>;
template <typename T>
using max_heap = priority_queue<T>;
template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
//find_by_order(k): returns iterator to k-th smallest element (0-based)
//order_of_key(x): returns number of elements strictly less than x
#define ll long long int
#define ld long double
#define nl cout<<"\n"
#define re return 0
#define fs first
#define sc second
#define pb push_back
#define MOD 1000000007
#define pii pair<ll,ll>

#define vl vector<ll>
#define vll vector<vector<ll>>
#define vpii vector<pair<ll,ll>>
#define vvpii vector<vector<pair<ll,ll>>>
#define vb vector<bool>
#define vbb vector<vector<bool>>
#define vc vector<char>
#define vcc vector<vector<char>>
#define vs vector<string>
#define vss vector<vector<string>>

#define all(vec) vec.begin(), vec.end()
#define allr(vec) vec.rbegin(), vec.rend()
#define sahi(vec) sort(vec.begin(),vec.end())
#define ulta(vec) sort(vec.rbegin(),vec.rend())

#define fori(a,b) for(ll i=a;i<b;i++)
#define forj(a,b) for(ll j=a;j<b;j++)
#define fork(a,b) for(ll k=a;k<b;k++)
#define forr(a,b) for(ll r=a;r>=b;r--)

#define yes(expr) (expr)? cout<<"yes" : cout<<"no"
#define Yes(expr) (expr)? cout<<"Yes" : cout<<"No"
#define YES(expr) (expr)? cout<<"YES" : cout<<"NO"
#define print(vec) for(auto x : vec) cout<<x<<" "

#define io ios_base::sync_with_stdio(false);cin.tie(nullptr)

template <typename A, typename B>
istream& operator>>(istream &in, pair<A,B> &p) {
    in >> p.first >> p.second;
    return in;
}
template <typename T>
istream& operator>>(istream &in, vector<T> &v) {
    for (auto &x : v) in >> x;
    return in;
}

template <typename A, typename B>
ostream& operator<<(ostream &out, const pair<A,B> &p) {
    out << p.first << " " << p.second;
    return out;
}
template <typename T>
ostream& operator<<(ostream &out, const vector<T> &v) {
    for (auto &x : v) out << x << " ";
    return out;
}

class SCC {
    vector<bool> vis;
    vector<int> order;

    void dfs1(int u) {
        vis[u] = true;
        for (int v : g[u])
            if (!vis[v])
                dfs1(v);
        order.push_back(u);
    }

    void dfs2(int u, vector<int>& comp) {
        vis[u] = true;
        comp.push_back(u);
        for (int v : rg[u])
            if (!vis[v])
                dfs2(v, comp);
    }

    void find_scc(int n) {
        vis.assign(n, false);
        order.clear();

        // 1st DFS to get finishing order
        for (int i = 0; i < n; ++i)
            if (!vis[i])
                dfs1(i);

        vis.assign(n, false);
        reverse(order.begin(), order.end());

        scc.clear();
        component_id.assign(n, -1);
        int id = 0;

        // 2nd DFS on reversed graph to get SCCs
        for (int u : order)
            if (!vis[u]) {
                vector<int> comp;
                dfs2(u, comp);
                for (int v : comp)
                    component_id[v] = id;
                scc.push_back(comp);
                id++;
            }
    }

    void build_condensed_graph() {
        int k = scc.size();
        dag.assign(k, {});

        // Avoid parallel edges without hashing
        vector<int> added(k, -1);

        for (int cu = 0; cu < k; cu++) {
            for (int u : scc[cu]) {
                for (int v : g[u]) {
                    int cv = component_id[v];

                    if (cu != cv && added[cv] != cu) {
                        dag[cu].push_back(cv);
                        added[cv] = cu;
                    }
                }
            }
        }
    }

public:
    vector<int> component_id;		// SCC ID of each vertex
    vector<vector<int>> dag;		// Condensed DAG of SCCs
    vector<vector<int>> g, rg, scc;	// Original, reversed graph and SCCs

    SCC(int n, const vector<pair<int,int>>& edges) {
        g.assign(n, {});
        rg.assign(n, {});

        for (auto& e : edges) {
            int u = e.first, v = e.second;
            g[u].push_back(v);
            rg[v].push_back(u);
        }

        find_scc(n);
        build_condensed_graph();
    }
};

// ==================== Usage Example ====================

#if 0
int main() {
    int n, m;
    cin >> n >> m;

    vector<pair<int,int>> edges(m);

    for (int i = 0; i < m; i++) {
        cin >> edges[i].first >> edges[i].second;
        edges[i].first--;
        edges[i].second--;	// Zero-based indexing
    }

    SCC scc(n, edges);

    // Number of SCCs
    cout << (int)scc.scc.size() << "\n";

    // Component IDs for each vertex
    for (int i = 0; i < n; i++)
        cout << scc.component_id[i] << " ";
    cout << "\n";

    // Condensed DAG edges
    for (int i = 0; i < (int)scc.dag.size(); i++) {
        cout << "Component " << i << ":";
        for (int v : scc.dag[i])
            cout << " " << v;
        cout << "\n";
    }

    return 0;
}
#endif

int main()
{
    io;
    ll t = 1;
    cin>>t;
    while(t--)
    {
        
    }
    return 0;
}