class Solution {
public:
    string convert(string s, int numRows) {
        if (numRows == 1 || numRows >= static_cast<int>(s.size())) {
            return s;
        }

        vector<string> rows(numRows);
        int row = 0;
        int direction = 1;

        for (char ch : s) {
            rows[row] += ch;

            if (row == 0) {
                direction = 1;   // Move down from the top row.
            } else if (row == numRows - 1) {
                direction = -1;  // Move up from the bottom row.
            }

            row += direction;
        }

        string result;
        result.reserve(s.size());
        for (const string& line : rows) {
            result += line;
        }
        return result;
    }
};
