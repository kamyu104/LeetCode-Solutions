// Time:  O((nlogr + q) * logn), r = max(nums)
// Space: O(n + q)

// difference array, fenwick tree
class BIT {
public:
    BIT(const vector<int>& nums) : bit_(size(nums) + 1) {  // 0-indexed
        for (int i = 1; i < bit_.size(); ++i) {
            bit_[i] = nums[i - 1] + bit_[i - 1];
        }
        for (int i = bit_.size() - 1; i >= 1; --i) {
            int last_i = i - lower_bit(i);
            bit_[i] -= bit_[last_i];
        }
    }
    
    void add(int i, int64_t val) {
        ++i;
        for (; i < size(bit_); i += lower_bit(i)) {
            bit_[i] += val;
        }
    }

    int64_t query(int i) const {
        ++i;
        int64_t total = 0;
        for (; i > 0; i -= lower_bit(i)) {
            total += bit_[i];
        }
        return total;
    }

private:
    inline int lower_bit(int i) const {
        return i & -i;
    }
    
    vector<int64_t> bit_;
};

class Solution {
public:
    vector<long long> countSubarrays(vector<int>& nums, vector<vector<int>>& queries) {
        vector<vector<pair<int, int>>> groups(size(nums));
        for (int i = 0; i < size(queries); ++i) {
            groups[queries[i][1]].emplace_back(queries[i][0], i);
        }
        vector<int> idx(size(nums));
        iota(begin(idx), end(idx), 0);
        BIT bit1(vector<int>(size(nums), 1)), bit2(idx);
        vector<int> ands(nums), gcds(nums);
        vector<long long> result(size(queries));
        for (int r = 0; r < size(nums); ++r) {
            for (int j = r - 1; j >= 0; --j) {
                const auto& a = ands[j] & nums[r];
                const auto& g = gcd(gcds[j], nums[r]);
                if (a == ands[j] && g == gcds[j]) {
                    break;
                }
                const auto& d = (a == g) - (ands[j] == gcds[j]);
                if (d) {
                    bit1.add(j, d);
                    bit2.add(j, 1LL * d * r);
                }
                ands[j] = a;
                gcds[j] = g;
            }
            for (const auto& [l, i] : groups[r]) {
                result[i] = (r + 1) * (bit1.query(r) - bit1.query(l - 1)) - (bit2.query(r) - bit2.query(l - 1));
            }
        }
        return result;
    }
};
