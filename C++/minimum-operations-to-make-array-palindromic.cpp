// Time:  O(n)
// Space: O(n)

// coordinate compression, union find
class UnionFind {
public:
    UnionFind(int n)
        : set_(n)
        , rank_(n) {
        iota(set_.begin(), set_.end(), 0);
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
        return true;
    }

private:
    vector<int> set_;
    vector<int> rank_;
};

class Solution {
public:
    int minOperations(vector<int>& nums) {
        unordered_map<int, int> lookup;
        for (const auto& x : nums) {
            if (lookup.count(x)) {
                continue;
            }
            lookup[x] = size(lookup);
        }
        int result = 0;
        UnionFind uf(size(lookup));
        for (int i = 0; 2 * i < size(nums); ++i) {
            result += uf.union_set(lookup[nums[i]], lookup[nums[(size(nums) - 1) - i]]);
        }
        return result;
    }
};
