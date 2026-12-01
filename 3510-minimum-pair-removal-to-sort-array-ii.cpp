class Solution {
public:
    int minimumPairRemoval(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<long long> value(nums.begin(), nums.end());
        vector<int> prev(n), next(n);

        for (int i = 0; i < n; ++i) {
            prev[i] = i - 1;
            next[i] = i + 1;
        }

        // Each entry is {adjacent pair sum, original left index}.
        set<pair<long long, int>> pairs;
        int descents = 0;

        auto addPair = [&](int left) {
            if (left < 0 || next[left] == n) return;
            int right = next[left];
            pairs.emplace(value[left] + value[right], left);
            descents += (value[left] > value[right]);
        };

        auto removePair = [&](int left) {
            if (left < 0 || next[left] == n) return;
            int right = next[left];
            pairs.erase({value[left] + value[right], left});
            descents -= (value[left] > value[right]);
        };

        for (int i = 0; i + 1 < n; ++i) {
            addPair(i);
        }

        int operations = 0;
        while (descents > 0) {
            int left = pairs.begin()->second;
            int right = next[left];
            int before = prev[left];
            int after = next[right];

            // Remove the affected pairs while their old values are available.
            removePair(before);
            removePair(left);
            removePair(right);

            // Keep the merged value at the left index and unlink the right.
            value[left] += value[right];
            next[left] = after;
            if (after < n) {
                prev[after] = left;
            }

            addPair(before);
            addPair(left);
            ++operations;
        }

        return operations;
    }
};
