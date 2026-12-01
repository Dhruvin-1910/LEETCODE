class Solution {
public:
    int minimumIndex(vector<int>& capacity, int itemSize) {
        int bestIndex = -1;

        for (int i = 0; i < static_cast<int>(capacity.size()); ++i) {
            if (capacity[i] < itemSize) continue;

            if (bestIndex == -1 || capacity[i] < capacity[bestIndex]) {
                bestIndex = i;
            }
        }

        return bestIndex;
    }
};
