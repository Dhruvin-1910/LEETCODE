class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0;
        int right = static_cast<int>(height.size()) - 1;
        int bestArea = 0;

        while (left < right) {
            int width = right - left;
            int area = width * min(height[left], height[right]);
            bestArea = max(bestArea, area);

            if (height[left] <= height[right]) {
                ++left;
            } else {
                --right;
            }
        }

        return bestArea;
    }
};
