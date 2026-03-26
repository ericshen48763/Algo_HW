#include <iostream>
#include <vector>
#include <algorithm>
#include <tuple>
using namespace std;
struct Activity {
    int index;
    int start;
    int finish;
};
bool compareByFinishTime(const Activity& a, const Activity& b) {
    return a.finish < b.finish;
}
pair<int, vector<int>> activitySelection(vector<Activity>& activities) {
    sort(activities.begin(), activities.end(), compareByFinishTime);
    vector<int> selectedActivities;
    int maxStartTime = 0;
    for (const auto& activity : activities) {
        maxStartTime = max(maxStartTime, activity.start);
    }
    int lastFinishTime = -1;
    for (const auto& activity : activities) {
        if (activity.start >= lastFinishTime || activity.start == maxStartTime) {
            selectedActivities.push_back(activity.index);
            lastFinishTime = activity.finish;
        }
    }
    sort(selectedActivities.begin(), selectedActivities.end()); // 按活動編號排序
    return {selectedActivities.size(), selectedActivities};
}
int main() {
    int n;
    cin >> n;
    vector<int> startTimes(n), finishTimes(n);
    for (int i = 0; i < n; ++i) cin >> startTimes[i];
    for (int i = 0; i < n; ++i) cin >> finishTimes[i];
    vector<Activity> activities;
    for (int i = 0; i < n; ++i) {
        activities.push_back({i + 1, startTimes[i], finishTimes[i]});
    }
    auto [maxActivities, selectedActivities] = activitySelection(activities);
    cout << maxActivities << endl;
    cout << "(";
    for (size_t i = 0; i < selectedActivities.size(); ++i) {
        cout << selectedActivities[i];
        if (i != selectedActivities.size() - 1) cout << ",";
    }
    cout << ")" << endl;
    return 0;
}
