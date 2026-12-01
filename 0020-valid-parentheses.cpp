class Solution {
public:
    bool isValid(string s) {
        stack<char> expected;

        for (char ch : s) {
            if (ch == '(') {
                expected.push(')');
            } else if (ch == '[') {
                expected.push(']');
            } else if (ch == '{') {
                expected.push('}');
            } else {
                if (expected.empty() || expected.top() != ch) {
                    return false;
                }
                expected.pop();
            }
        }

        return expected.empty();
    }
};
