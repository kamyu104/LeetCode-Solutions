// Time:  O(E * (n + logE)) = O(E * (n + logV)) = O(n! * m * (n + log(n!))) = O(n! * m * (n + nlogn)) = O(n! * m * nlogn), n = len(nums), m = len(pre) <= n, V = n!, E = V * m = n! * m
// Space: O((V + E) * n) = O(E * n) = O(n! * m * n)

// dijkstra's algorithm
class Solution {
public:
    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {
        string start(cbegin(nums), cend(nums));
        string target(size(nums), 0);
        iota(begin(target), end(target), 0);
        if (start == target) {
            return 0;
        }
        unordered_map<string, int64_t> dist;
        dist[start] = 0;
        using P = pair<int64_t, string>;
        priority_queue<P, vector<P>, greater<P>> min_heap;
        min_heap.emplace(dist[start], move(start));
        while (!empty(min_heap)) {
            const auto [d, a] = min_heap.top(); min_heap.pop();
            if (d != dist[a]) {
                continue;
            }
            if (a == target) {
                return d;
            }
            for (int i = 0; i < size(pre); ++i) {
                if (pre[i] == 1) {
                    continue;
                }
                auto na = a;
                reverse(begin(na), begin(na) + pre[i]);
                const auto& nd = d + cost[i];
                if (dist.count(na) && nd >= dist[na]) {
                    continue;
                }
                dist[na] = nd;
                min_heap.emplace(dist[na], move(na));
            }
        }
        return -1;
    }
};
