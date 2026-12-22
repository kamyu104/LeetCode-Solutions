// Time:  O(n)
// Space: O(n)

// hash table
class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        return size(nums) - size(unordered_set<int>(cbegin(nums), cend(nums)));
    }
};
