class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        int n = nums.size();
        
        // 1. Monotonic stack to find [L[i], R[i]] where nums[i] is the minimum
        vector<int> L(n), R(n), st;
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && nums[st.back()] > nums[i]) st.pop_back();
            L[i] = st.empty() ? 0 : st.back() + 1;
            st.push_back(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && nums[st.back()] > nums[i]) st.pop_back();
            R[i] = st.empty() ? n - 1 : st.back() - 1;
            st.push_back(i);
        }
        
        // 2. Sparse Table for Range Maximum Query (RMQ)
        int LOG = 17; // 2^17 = 131072 > 10^5
        vector<vector<int>> sp(LOG, vector<int>(n));
        for (int i = 0; i < n; ++i) sp[0][i] = nums[i];
        for (int k = 1; k < LOG; ++k) {
            int len = 1 << k;
            int half = len >> 1;
            for (int i = 0; i + len <= n; ++i) {
                sp[k][i] = max(sp[k - 1][i], sp[k - 1][i + half]);
            }
        }
        
        auto queryMax = [&](int l, int r) -> int {
            int k = 31 - __builtin_clz(r - l + 1);
            return max(sp[k][l], sp[k][r - (1 << k) + 1]);
        };
        
        long long ans = 0;
        
        // 3. Harmonic summation over multiples k * nums[i]
        for (int i = 0; i < n; ++i) {
            int mn = nums[i];
            int lBound = L[i], rBound = R[i];
            int mxInRange = queryMax(lBound, rBound);
            long long totalSub = 1LL * (i - lBound + 1) * (rBound - i + 1);
            
            // For k = 1, max >= mn is always true for all subarrays where mn is min
            ans += totalSub;
            
            // For k >= 2, subtract subarrays where max < k * mn
            for (int k = 2; 1LL * k * mn <= mxInRange; ++k) {
                int target = k * mn;
                
                // Find smallest l in [lBound, i] such that max(l, i) < target
                int lo = lBound, hi = i, bestL = i + 1;
                while (lo <= hi) {
                    int mid = lo + (hi - lo) / 2;
                    if (queryMax(mid, i) < target) {
                        bestL = mid;
                        hi = mid - 1;
                    } else {
                        lo = mid + 1;
                    }
                }
                
                // Find largest r in [i, rBound] such that max(i, r) < target
                lo = i; hi = rBound;
                int bestR = i - 1;
                while (lo <= hi) {
                    int mid = lo + (hi - lo) / 2;
                    if (queryMax(i, mid) < target) {
                        bestR = mid;
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
                
                long long bad = 1LL * (i - bestL + 1) * (bestR - i + 1);
                ans += (totalSub - bad);
            }
        }
        
        return ans;
    }
};
