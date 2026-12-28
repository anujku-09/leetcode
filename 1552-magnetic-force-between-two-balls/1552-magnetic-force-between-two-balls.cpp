class Solution {
public:
    int maxDistance(vector<int>& position, int m) {
        sort(position.begin(), position.end());
        int n = position.size();

        int low = 1;
        int high = position[n - 1] - position[0];
        int ans = 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (canPlaceBalls(position, m, mid)) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return ans;
    }

    bool canPlaceBalls(const vector<int>& position, int m, int minDist) {
        int ballsPlaced = 1;
        int lastPos = position[0];

        for (int i = 1; i < position.size(); i++) {
            if (position[i] - lastPos >= minDist) {
                ballsPlaced++;
                lastPos = position[i];

                if (ballsPlaced == m) return true;
            }
        }
        return false;
    }
};