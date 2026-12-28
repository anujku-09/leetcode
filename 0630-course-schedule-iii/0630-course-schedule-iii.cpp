class Solution {
public:
    int scheduleCourse(vector<vector<int>>& courses) {
        sort(courses.begin(), courses.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });

        priority_queue<int> maxHeap;
        int tot_time = 0;

        for(const auto& course : courses) {
            int dur = course[0];
            int last_day = course[1];

            tot_time +=  dur;
            maxHeap.push(dur);

            if(tot_time > last_day) {
                tot_time -= maxHeap.top();
                maxHeap.pop();
        }
        }
        return maxHeap.size();
    }
};