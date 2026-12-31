class Solution {
    const int OFFSET = 10001;
    const int MAX_VAL = 20001;
    vector<int> bit;

    void add(int i, int delta) {
        while(i <= MAX_VAL) {
            bit[i] += delta;
            i += (i & -i);
        }
    }

    int prefixSum(int i) {
        int sum = 0;
        while(i > 0) {
            sum += bit[i];
            i -= (i & -i);
        }
        return sum;
    }

public:
    vector<int> countSmaller(vector<int>& nums) {
        int n = nums.size();
        bit.assign(MAX_VAL + 1, 0);
        vector<int> ans(n, 0);

        for(int i = n - 1; i >= 0; i--) {
            int x = nums[i] + OFFSET;
            ans[i] = prefixSum(x - 1);
            add(x, 1);
        }
        return ans;
    }
};