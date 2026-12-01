class Solution {
public:
    int myAtoi(string s) {
        int i = 0;
        int n = static_cast<int>(s.size());

        while (i < n && s[i] == ' ') {
            ++i;
        }

        int sign = 1;
        if (i < n && (s[i] == '+' || s[i] == '-')) {
            if (s[i] == '-') sign = -1;
            ++i;
        }

        long long value = 0;
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            int digit = s[i] - '0';
            value = value * 10 + digit;

            if (sign == 1 && value > INT_MAX) return INT_MAX;
            if (sign == -1 && -value < INT_MIN) return INT_MIN;

            ++i;
        }

        return static_cast<int>(sign * value);
    }
};
