// Time:  O(n + qlogn)
// Space: O(n)

// fenwick tree
class BIT {
public:
    BIT(const vector<int64_t>& nums) : bit_(size(nums) + 1) {  // 0-indexed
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
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) {
        vector<int64_t> tmp(cbegin(nums), cend(nums));
        BIT bit1(tmp);
        for (int i = 0; i < size(nums); ++i) {
            tmp[i] *= i;
        }
        BIT bit2(tmp);
        vector<long long> result;
        for (const auto& q : queries) {
            if (q[0] != 1) {
                const auto& l = q[1], &r = q[2];
                result.emplace_back((bit2.query(r) - bit2.query(l - 1)) - (l - 1) * (bit1.query(r) - bit1.query(l - 1)));
                continue;
            }
            const auto& i = q[1], &x = q[2];
            const int64_t diff = x - nums[i];
            if (!diff) {
                continue;
            }
            nums[i] = x;
            bit1.add(i, diff);
            bit2.add(i, i * diff);
        }
        return result;
    }
};
