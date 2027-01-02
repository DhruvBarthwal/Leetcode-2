class Solution {
    using ll = long long;
    using Row = array<ll, 5>;
    using Mat = array<Row, 5>;
    static constexpr ll NEG = -1e18;

    int sz = 1;
    vector<Mat> t;

    // push the 5 states through one block
    Row apply(const Row& v, const Mat& m) {
        Row res;
        res.fill(NEG);
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 5; j++)
                res[j] = max(res[j], v[i] + m[i][j]);
        return res;
    }

    // block for a single element with gain w
    Mat leaf(ll w) {
        Mat m;
        for (auto& row : m) row.fill(NEG);
        for (int i = 0; i < 5; i++) {
            m[i][i] = i % 2 ? w : 0;                    // stay
            if (i < 4) m[i][i + 1] = i % 2 ? 0 : w;     // move ahead
        }
        return m;
    }

    // visit blocks covering [l, r], left to right
    void query(int node, int lo, int hi, int l, int r, Row& dp) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) {
            dp = apply(dp, t[node]);
            return;
        }
        int mid = (lo + hi) / 2;
        query(2 * node, lo, mid, l, r, dp);
        query(2 * node + 1, mid + 1, hi, l, r, dp);
    }

public:
    vector<ll> maximumSum(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        while (sz < n) sz *= 2;
        t.assign(2 * sz, leaf(0));

        vector<ll> pref(n + 1, 0), ans;
        for (int i = 0; i < n; i++) {
            pref[i + 1] = pref[i] + nums[i];
            t[sz + i] = leaf(-2LL * nums[i]);
        }

        for (int i = sz - 1; i > 0; i--)
            for (int k = 0; k < 5; k++)
                t[i][k] = apply(t[2 * i][k], t[2 * i + 1]);

        for (auto& q : queries) {
            Row dp = {0, NEG, NEG, NEG, NEG};
            query(1, 0, sz - 1, q[0], q[1], dp);
            ans.push_back(pref[q[1] + 1] - pref[q[0]] + *max_element(dp.begin(), dp.end()));
        }
        return ans;
    }
};