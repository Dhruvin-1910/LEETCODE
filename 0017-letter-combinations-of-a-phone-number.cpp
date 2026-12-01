class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        static const string keypad[] = {
            "", "", "abc", "def", "ghi", "jkl",
            "mno", "pqrs", "tuv", "wxyz"
        };

        vector<string> result;
        string current(digits.size(), ' ');

        auto generate = [&](auto& self, size_t index) -> void {
            if (index == digits.size()) {
                result.push_back(current);
                return;
            }

            for (char letter : keypad[digits[index] - '0']) {
                current[index] = letter;
                self(self, index + 1);
            }
        };

        generate(generate, 0);
        return result;
    }
};
