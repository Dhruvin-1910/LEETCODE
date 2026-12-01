class Solution {
public:
    string removeOccurrences(string s, string part) {
        string result;
        result.reserve(s.size());
        const size_t m = part.size();

        for (char ch : s) {
            result.push_back(ch);

            if (result.size() >= m) {
                size_t start = result.size() - m;
                if (result.compare(start, m, part) == 0) {
                    result.resize(start);
                }
            }
        }

        return result;
    }
};
