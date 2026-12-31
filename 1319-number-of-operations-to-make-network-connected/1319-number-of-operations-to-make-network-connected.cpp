class Solution {
    struct DSU {
        vector<int> par, sz;
        DSU(int n) {
            par.resize(n);
            sz.assign(n, 1);
            for(int i = 0; i < n; i++) par[i] = i;
        }
        int find(int x) {
            if(par[x] == x) return x;
            return par[x] = find(par[x]);
        }
        bool unite(int u, int v) {
            u = find(u);
            v = find(v);
            if (u == v) return false;
            if(sz[u] < sz[v]) swap(u, v);
            par[v] = u;
            sz[u] += sz[v];
            return true;
        }
    };

public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        if(connections.size() < n - 1) return -1;
        DSU dsu(n);
        int comp = n;
        for (auto& e : connections) {
            if(dsu.unite(e[0], e[1])) {
                comp--;
            }
        }
        return comp - 1;
    }
};