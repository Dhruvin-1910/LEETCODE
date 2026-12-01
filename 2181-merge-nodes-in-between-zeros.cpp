class Solution {
public:
    ListNode* mergeNodes(ListNode* head) {
        ListNode* group = head->next;  // Skip the leading zero.
        ListNode* result = group;

        while (group != nullptr) {
            int sum = 0;
            ListNode* current = group;

            while (current->val != 0) {
                sum += current->val;
                current = current->next;
            }

            group->val = sum;
            group->next = current->next;  // First node after the closing zero.
            group = group->next;
        }

        return result;
    }
};
