class Solution {
    struct DSU {
        vector<int> par, sz;
        DSU(int n) {
            par.resize(n);
            sz.assign(n, 1);
            for(int i = 0; i < n; i++) {
                par[i] = i;
            }
        }
        
        int find(int x) {
            if(par[x] == x) return x;
            return par[x] = find(par[x]);
        }

        bool unite(int u, int v) {
            u = find(u);
            v= find(v);
            if(u == v) return false;
            if(sz[u] < sz[v]) swap(u, v);
            par[v] = u;
            sz[u] += sz[v];
            return true;
        }
    };

public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        DSU dsu(n);
        int provinces = n;
        for(int i = 0; i < n; i++) {
            for(int j = i + 1; j < n; j++) {
                if(isConnected[i][j] == 1 && dsu.unite(i, j)) {
                    provinces--;
                }
            }
        }
        return provinces;
    }
};