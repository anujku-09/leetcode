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
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<array<int, 3>> edges;
        for(int i = 0; i < n; i++) {
            for(int j = i + 1; j < n; j++) {
                int w = abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]);
                edges.push_back({w, i, j});
            }
        }
        sort(edges.begin(), edges.end());

        DSU dsu(n);
        int cost = 0, used = 0;

        for(auto& [w, u, v] : edges) {
            if(dsu.unite(u, v)) {
                cost += w;
                used++;
                if(used == n - 1) break;
            }
        }
        return cost;
    }
};