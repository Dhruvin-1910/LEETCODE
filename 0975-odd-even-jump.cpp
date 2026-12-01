class Solution {
public:
    int oddEvenJumps(vector<int>& arr) {
        int n = static_cast<int>(arr.size());
        vector<bool> odd(n, false), even(n, false);

        // The last index already reaches the end with zero jumps.
        odd[n - 1] = even[n - 1] = true;
        int goodStarts = 1;

        // Each value maps to its smallest index to the right of i.
        map<int, int> nextIndex;
        nextIndex[arr[n - 1]] = n - 1;

        for (int i = n - 2; i >= 0; --i) {
            // Odd jump: smallest value >= arr[i].
            auto higher = nextIndex.lower_bound(arr[i]);
            if (higher != nextIndex.end()) {
                odd[i] = even[higher->second];
            }

            // Even jump: largest value <= arr[i].
            auto above = nextIndex.upper_bound(arr[i]);
            if (above != nextIndex.begin()) {
                --above;
                even[i] = odd[above->second];
            }

            if (odd[i]) ++goodStarts;
            nextIndex[arr[i]] = i;
        }

        return goodStarts;
    }
};
