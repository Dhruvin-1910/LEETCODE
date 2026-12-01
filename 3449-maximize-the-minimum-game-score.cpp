class Solution {
public:
    long long maxScore(vector<int>& points, int m) {
        int n = static_cast<int>(points.size());
        if (m < n) return 0;

        auto canReach = [&](long long target) {
            long long moves = 0;
            long long priorVisits = 0;

            for (int i = 0; i < n; ++i) {
                long long required = (target + points[i] - 1) / points[i];
                long long missing = required - priorVisits;

                // The last game may already be satisfied by earlier moves.
                if (i == n - 1 && missing <= 0) break;

                // Enter i once, then make round trips for any extra visits.
                long long roundTrips = max(0LL, missing - 1);
                moves += 1 + 2 * roundTrips;
                if (moves > m) return false;

                priorVisits = roundTrips;
            }
            return true;
        };

        long long low = 0;
        long long high = 1LL * m * *min_element(points.begin(), points.end());

        while (low < high) {
            long long mid = low + (high - low + 1) / 2;
            if (canReach(mid)) {
                low = mid;
            } else {
                high = mid - 1;
            }
        }

        return low;
    }
};
