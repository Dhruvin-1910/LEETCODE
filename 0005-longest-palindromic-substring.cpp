class Solution {
public:
    string longestPalindrome(string s) {
        int n = static_cast<int>(s.size());
        int bestStart = 0;
        int bestLength = 0;

        auto expand = [&](int left, int right) {
            while (left >= 0 && right < n && s[left] == s[right]) {
                --left;
                ++right;
            }

            // The matching substring runs from left + 1 to right - 1.
            int length = right - left - 1;
            if (length > bestLength) {
                bestStart = left + 1;
                bestLength = length;
            }
        };

        for (int i = 0; i < n; ++i) {
            expand(i, i);      // Odd length, such as "bab"
            expand(i, i + 1);  // Even length, such as "bb"
        }

        return s.substr(bestStart, bestLength);
    }
};
