class Solution {
    int m;
    vector<long long> vals;
    vector<int> bit;

    void add(int i, int delta) {
        while(i <= m) {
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

    int getRank(long long x) {
        return lower_bound(vals.begin(), vals.end(), x) - vals.begin() + 1;
    }

public:
    int reversePairs(vector<int>& nums) {
        int n = nums.size();
        vals.clear();

        for(int x : nums) {
            vals.push_back(x);
            vals.push_back(2LL * x);
        }
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        m = vals.size();
        bit.assign(m + 1, 0);

        int ans = 0;
        for(int i = n - 1; i >= 0; i--) {
            ans += prefixSum(getRank(nums[i]) - 1);
            add(getRank(2LL * nums[i]), 1);
        }
        return ans;
    }
};