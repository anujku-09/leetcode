class Solution {
public:
    int minRefuelStops(int target, int startFuel, vector<vector<int>>& stations) {
        priority_queue<int> maxHeap;
        int stops = 0;
        int i = 0;
        int n = stations.size();
        long long maxReach = startFuel;

        while(maxReach < target) {
            while(i < n && stations[i][0] <= maxReach) {
                maxHeap.push(stations[i][1]);
                i++;
            }
            if(maxHeap.empty()) {
                return -1;
            }
            maxReach += maxHeap.top();
            maxHeap.pop();
            stops++;
        }
        return stops;
    }
};