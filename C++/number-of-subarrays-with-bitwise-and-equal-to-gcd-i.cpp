// Time:  O(nlogr), r = max(r)
// Space: O(logr)

// dp
class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        int64_t result = 0;
        vector<tuple<int, int, int64_t>> dp;
        for (const auto& x : nums) {
            vector<tuple<int, int, int64_t>> new_dp = {{x, x, 1}};
            for (const auto& [a, g, c] : dp) {
                const auto& na = a & x, &ng = gcd(g, x);
                if (na == get<0>(new_dp.back()) && ng == get<1>(new_dp.back()) ) {
                    get<2>(new_dp.back()) += c;
                } else {
                    if (get<0>(new_dp.back()) == get<1>(new_dp.back())) {
                        result += get<2>(new_dp.back()) ;
                    }
                    new_dp.push_back({na, ng, c});
                }
                if (get<0>(new_dp.back()) == 0 && get<1>(new_dp.back()) == 1) {
                    break;
                }
            }
            if (get<0>(new_dp.back()) == get<1>(new_dp.back())) {
                result += get<2>(new_dp.back()) ;
            }
            dp = move(new_dp);
        }
        return result;
    }
};
