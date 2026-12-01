class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> seen;  // Number -> earlier index

        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            int needed = target - nums[i];
            auto match = seen.find(needed);

            if (match != seen.end()) {
                return {match->second, i};
            }

            seen[nums[i]] = i;
        }

        return {};
    }
};
