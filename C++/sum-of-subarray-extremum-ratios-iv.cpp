// Time:  O(rlogn), r = max(nums)
// Space: O(r)

// math, mono stack, union find, array-based linked list
class UnionFind {  // Time: O(n * alpha(n)), Space: O(n)
public:
    UnionFind(int n)
        : set_(n)
        , rank_(n)
        , left_(n)
        , right_(n) {
        iota(begin(set_), end(set_), 0);
        iota(begin(left_), end(left_), 0);  // added
        iota(begin(right_), end(right_), 0);  // added
    }

    int find_set(int x) {
        if (set_[x] != x) {
            set_[x] = find_set(set_[x]);  // Path compression.
        }
        return set_[x];
    }

    bool union_set(int x, int y) {
        x = find_set(x), y = find_set(y);
        if (x == y) {
            return false;
        }
        if (rank_[x] > rank_[y]) {
            swap(x, y);
        }
        set_[x] = y;  // Union by rank.
        if (rank_[x] == rank_[y]) {
            ++rank_[y];
        }
        left_[y] = min(left_[x], left_[y]);  // added
        right_[y] = max(right_[x], right_[y]);  // added
        return true;
    }

    int left_set(int x) {  // added
        return left_[find_set(x)];
    }

    int right_set(int x) {  // added
        return right_[find_set(x)];
    }

private:
    vector<int> set_;
    vector<int> rank_;
    vector<int> left_;  // added
    vector<int> right_;  // added
};

class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        vector<int> left(size(nums), -1), right(size(nums), size(nums));
        vector<int> stk;
        for (int i = 0; i < size(nums); ++i) {
            while (!empty(stk) && nums[stk.back()] > nums[i]) {
                right[stk.back()] = i;
                stk.pop_back();
            }
            if (!empty(stk)) {
                left[i] = stk.back();
            }
            stk.emplace_back(i);
        }
        vector<int> head(ranges::max(nums) + 1, -1);
        vector<int> nxt(size(nums), -1);
        const auto& push = [&](int t, int i) {
            if (t >= size(head)) {
                return;
            }
            nxt[i] = head[t];
            head[t] = i;
        };

        vector<int> lookup(size(head), -1);
        for (int i = 0; i < size(nums); ++i) {
            lookup[nums[i]] = i;
            push(2 * nums[i], i);
        }
        UnionFind uf(size(nums));
        int64_t result = (size(nums) + 1LL) * size(nums) / 2;
        for (int t = 2; t < size(head); ++t) {
            for (int i = head[t], ni; i != -1; i = ni) {
                ni = nxt[i];
                const int64_t a = max(uf.left_set(i) - 1, left[i]);
                const int64_t b = min(uf.right_set(i) + 1, right[i]);
                result += static_cast<int64_t>(i - left[i]) * (right[i] - i) - (i - a) * (b - i);
                push(t + nums[i], i);
            }
            const auto& i = lookup[t];
            if (i == -1) {
                continue;
            }
            if (i - 1 >= 0 && nums[i - 1] < t) {
                uf.union_set(i, i - 1);
            }
            if (i + 1 < size(nums) && nums[i + 1] < t) {
                uf.union_set(i, i + 1);
            }
        }
        return result;
    }
};

// Time:  O(rlogn), r = max(nums)
// Space: O(r)
// math, mono stack, union find
class Solution2 {
public:
    long long extremumRatioSum(vector<int>& nums) {
        vector<int> left(size(nums), -1), right(size(nums), size(nums));
        vector<int> stk;
        for (int i = 0; i < size(nums); ++i) {
            while (!empty(stk) && nums[stk.back()] > nums[i]) {
                right[stk.back()] = i;
                stk.pop_back();
            }
            if (!empty(stk)) {
                left[i] = stk.back();
            }
            stk.emplace_back(i);
        }
        vector<vector<int>> buckets(ranges::max(nums) + 1);
        vector<int> lookup(size(buckets), -1);
        for (int i = 0; i < size(nums); ++i) {
            lookup[nums[i]] = i;
            if (2 * nums[i] < size(buckets)) {
                buckets[2 * nums[i]].emplace_back(i);
            }
        }
        UnionFind uf(size(nums));
        int64_t result = (size(nums) + 1LL) * size(nums) / 2;
        for (int t = 2; t < size(buckets); ++t) {
            const auto curr = move(buckets[t]);
            for (const auto& i : curr) {
                const int64_t a = max(uf.left_set(i) - 1, left[i]);
                const int64_t b = min(uf.right_set(i) + 1, right[i]);
                result += static_cast<int64_t>(i - left[i]) * (right[i] - i) - (i - a) * (b - i);
                if (t + nums[i] < size(buckets)) {
                    buckets[t + nums[i]].emplace_back(i);
                }
            }
            const auto& i = lookup[t];
            if (i == -1) {
                continue;
            }
            if (i - 1 >= 0 && nums[i - 1] < t) {
                uf.union_set(i, i - 1);
            }
            if (i + 1 < size(nums) && nums[i + 1] < t) {
                uf.union_set(i, i + 1);
            }
        }
        return result;
    }
};
