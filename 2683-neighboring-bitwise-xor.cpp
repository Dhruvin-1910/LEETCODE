class Solution {
public:
    bool doesValidArrayExist(vector<int>& derived) {
        int totalXor = 0;

        for (int bit : derived) {
            totalXor ^= bit;
        }

        return totalXor == 0;
    }
};
