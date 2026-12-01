class Solution {
public:
    vector<int> findIndices(vector<int>& nums, int indexDifference, int valueDifference) {
        int n = static_cast<int>(nums.size());
        int minIndex = 0;
        int maxIndex = 0;

        for (int j = indexDifference; j < n; ++j) {
            int eligible = j - indexDifference;

            if (nums[eligible] < nums[minIndex]) minIndex = eligible;
            if (nums[eligible] > nums[maxIndex]) maxIndex = eligible;

            if (nums[j] - nums[minIndex] >= valueDifference) {
                return {minIndex, j};
            }
            if (nums[maxIndex] - nums[j] >= valueDifference) {
                return {maxIndex, j};
            }
        }

        return {-1, -1};
    }
};
