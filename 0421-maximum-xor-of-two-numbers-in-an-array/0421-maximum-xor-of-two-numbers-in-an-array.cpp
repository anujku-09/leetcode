class Solution {
    struct Node {
        Node* nxt[2] = {};
    };
    Node* root = new Node();

    void insert(int x) {
        Node* curr = root;
        for(int i = 30; i >= 0; i--) {
            int bit = (x >> i) & 1;
            if(!curr->nxt[bit]) 
                curr->nxt[bit] = new Node();
            curr = curr->nxt[bit];
        }
    }

    int getMax(int x) {
        Node* curr = root;
        int res = 0;
        for(int i = 30; i >= 0; i--) {
            int bit = (x >> i) & 1;           // current bit of x
            int want = 1 - bit;               // opposite bit makes XOR = 1
            if (curr->nxt[want]) {
                res |= (1 << i);              // turn on bit i in answer
                curr = curr->nxt[want];         // take the opposite branch
            } else {
                curr = curr->nxt[bit];          // forced to take the same branch
            }
        }
        return res;
    }
public:
    int findMaximumXOR(vector<int>& nums) {
        for(int x : nums) insert(x);
        int ans = 0;
        for (int x : nums) {
            ans = max(ans, getMax(x));
        }
        return ans;
    }
};