class Solution {
    struct Node {
        Node* nxt[2] = {};
    };
    Node* root = new Node();

    void insert(int x) {
        Node* cur = root;
        for(int i = 30; i >= 0; i--) {
            int bit = (x >> i) & 1;
            if(!cur->nxt[bit]) {
                cur->nxt[bit] = new Node();
            }
            cur = cur->nxt[bit];
        }
    }

    int getMax(int x) {
        Node* cur = root;
        int res = 0;
        for(int i = 30; i >= 0; i--) {
            int bit = (x >> i) & 1;
            int want = 1 - bit;
            if(cur->nxt[want]) {
                res |= (1 << i);
                cur = cur->nxt[want];
            } else {
                cur = cur->nxt[bit];
            }
        }
        return res;
    }

public:
    vector<int> maximizeXor(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        int q = queries.size();
        sort(nums.begin(), nums.end());
        vector<array<int, 3>> oq(q);
        for(int i = 0; i < q; i++) {
            oq[i] = {queries[i][1], queries[i][0], i};
        }
        sort(oq.begin(), oq.end());
        vector<int> ans(q);
        int j = 0;
        for(auto& [m, x, idx] : oq) {
            while(j < n && nums[j] <= m) {
                insert(nums[j]);
                j++;
            }
            if(j == 0) {
                ans[idx] = -1;
            } else {
                ans[idx] = getMax(x);
            }
        }
        return ans;
    }
};