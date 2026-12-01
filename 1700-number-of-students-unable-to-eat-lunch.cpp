class Solution {
public:
    int countStudents(vector<int>& students, vector<int>& sandwiches) {
        int waiting[2] = {0, 0};

        for (int preference : students) {
            ++waiting[preference];
        }

        for (int sandwich : sandwiches) {
            if (waiting[sandwich] == 0) {
                break;
            }
            --waiting[sandwich];
        }

        return waiting[0] + waiting[1];
    }
};
