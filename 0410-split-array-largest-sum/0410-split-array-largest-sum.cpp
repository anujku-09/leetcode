class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        long long low = 0, high = 0;
        for(int x : nums) {
            low = max(low, (long long)x);
            high += x;
        }

        long long ans = high;
        while(low <= high) {
            long long mid = low + (high - low) / 2;
            if(canSplit(nums, k, mid)) {
                ans = mid;
                high = mid - 1;
            } else {
                low  = mid + 1;
            }
        } 
        return ans;
    }

    bool canSplit(const vector<int>& nums, int k, long long maxAllowedSum) {
        int subarraysCnt = 1;
        long long currSum = 0;
        for(int x : nums) {
            if(currSum + x <= maxAllowedSum) {
                currSum += x;
            } else {
                subarraysCnt++;
                currSum = x;
                
                if (subarraysCnt > k) return false;
            }
        }
        return true;
    }
};