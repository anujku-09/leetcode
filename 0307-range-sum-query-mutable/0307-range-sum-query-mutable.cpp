class NumArray {
    int n;
    vector<int> a;
    vector<int> bit;

    void add(int i, int delta) {
        while(i <= n) {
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
    NumArray(vector<int>& nums) {
        n = nums.size();
        a = nums;
        bit.assign(n + 1, 0);
        for(int i = 0; i < n; i++) {
            add(i + 1, nums[i]);
        }
    }
    
    void update(int index, int val) {
        int delta = val - a[index];
        a[index] = val;
        add(index + 1, delta);
    }
    
    int sumRange(int left, int right) {
        return prefixSum(right + 1) - prefixSum(left);
    }
};

/**
 * Your NumArray object will be instantiated and called as such:
 * NumArray* obj = new NumArray(nums);
 * obj->update(index,val);
 * int param_2 = obj->sumRange(left,right);
 */