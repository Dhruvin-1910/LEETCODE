class Solution {
    vector<int> ones;
    vector<bool> pendingFlip;

    void build(int node, int left, int right, const vector<int>& nums) {
        if (left == right) {
            ones[node] = nums[left];
            return;
        }

        int mid = left + (right - left) / 2;
        build(2 * node, left, mid, nums);
        build(2 * node + 1, mid + 1, right, nums);
        ones[node] = ones[2 * node] + ones[2 * node + 1];
    }

    void applyFlip(int node, int length) {
        ones[node] = length - ones[node];
        pendingFlip[node] = !pendingFlip[node];
    }

    void flipRange(int node, int left, int right, int from, int to) {
        if (from <= left && right <= to) {
            applyFlip(node, right - left + 1);
            return;
        }

        int mid = left + (right - left) / 2;

        // Bring both children up to date before changing part of this segment.
        if (pendingFlip[node]) {
            applyFlip(2 * node, mid - left + 1);
            applyFlip(2 * node + 1, right - mid);
            pendingFlip[node] = false;
        }

        if (from <= mid) {
            flipRange(2 * node, left, mid, from, to);
        }
        if (to > mid) {
            flipRange(2 * node + 1, mid + 1, right, from, to);
        }

        ones[node] = ones[2 * node] + ones[2 * node + 1];
    }

public:
    vector<long long> handleQuery(vector<int>& nums1, vector<int>& nums2,
                                  vector<vector<int>>& queries) {
        int n = static_cast<int>(nums1.size());
        ones.assign(4 * n, 0);
        pendingFlip.assign(4 * n, false);
        build(1, 0, n - 1, nums1);

        long long total = accumulate(nums2.begin(), nums2.end(), 0LL);
        vector<long long> answers;

        for (const auto& query : queries) {
            if (query[0] == 1) {
                flipRange(1, 0, n - 1, query[1], query[2]);
            } else if (query[0] == 2) {
                total += 1LL * query[1] * ones[1];
            } else {
                answers.push_back(total);
            }
        }

        return answers;
    }
};
