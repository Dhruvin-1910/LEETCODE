class Solution {
public:
    int validSubarraySize(vector<int>& nums, int threshold) {
        int n = static_cast<int>(nums.size());
        stack<int> indices;

        for (int right = 0; right <= n; ++right) {
            // At the end, process every index still on the stack.
            while (!indices.empty() &&
                   (right == n || nums[indices.top()] > nums[right])) {
                int minimum = nums[indices.top()];
                indices.pop();

                int left = indices.empty() ? -1 : indices.top();
                int length = right - left - 1;

                if (1LL * minimum * length > threshold) {
                    return length;
                }
            }

            if (right < n) {
                indices.push(right);
            }
        }

        return -1;
    }
};
