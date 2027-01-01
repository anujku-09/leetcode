class Solution {
    private int[] bit;
    private int m;
    private long[] vals;

    public int reversePairs(int[] nums) {
        int n = nums.length;
        long[] tmp = new long[2 * n];
        int k = 0;

        for (int x : nums) {
            tmp[k++] = x;
            tmp[k++] = 2L * x;
        }

        Arrays.sort(tmp);
        m = 0;
        vals = new long[2 * n];
        for (int i = 0; i < 2 * n; i++) {
            if (i == 0 || tmp[i] != tmp[i - 1]) {
                vals[m++] = tmp[i];
            }
        }

        bit = new int[m + 1];
        int ans = 0;

        for (int i = n - 1; i >= 0; i--) {
            ans += prefixSum(getRank(nums[i]) - 1);
            add(getRank(2L * nums[i]), 1);
        }

        return ans;
    }

    private int getRank(long x) {
        int l = 0, r = m - 1;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (vals[mid] < x) l = mid + 1;
            else r = mid;
        }
        return l + 1; // 1-based index for BIT
    }

    private void add(int idx, int val) {
        while (idx <= m) {
            bit[idx] += val;
            idx += idx & -idx;
        }
    }

    private int prefixSum(int idx) {
        int sum = 0;
        while (idx > 0) {
            sum += bit[idx];
            idx -= idx & -idx;
        }
        return sum;
    }
}