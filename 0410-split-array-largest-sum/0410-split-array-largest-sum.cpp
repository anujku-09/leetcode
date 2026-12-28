class Solution {
public:
int solve(int i, int c, const vector<int>& nums, vector<vector<int>>& dp) {
    int n = nums.size();
    if (c == 1) {
        int sum = 0;
        for (int idx = i; idx < n; idx++) sum += nums[idx];
        return sum;
    }

    if (dp[i][c] != -1) {
        return dp[i][c];
    }

    int best = INT_MAX;
    int leftSum = 0;

    for (int j = i; j <= n - c; j++) {
        leftSum += nums[j];
        int rightBest = solve(j + 1, c - 1, nums, dp);
        int worstOfThisCut = max(leftSum, rightBest);
        best = min(best, worstOfThisCut);
    }

    return dp[i][c] = best;
}

int splitArray(vector<int>& nums, int k) {
    int n = nums.size();
    vector<vector<int>> dp(n, vector<int>(k + 1, -1));
    return solve(0, k, nums, dp);
}
};