class Solution {
public:
    long long countPairs(vector<string>& words) {
        unordered_map<string, int> frequency;
        long long pairs = 0;

        for (const string& word : words) {
            string key = word;
            for (char& ch : key) {
                ch = 'a' + (ch - word[0] + 26) % 26;
            }

            int& seen = frequency[key];
            pairs += seen;
            ++seen;
        }

        return pairs;
    }
};
