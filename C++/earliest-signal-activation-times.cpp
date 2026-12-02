// Time:  O(n + mlogm)
// Space: O(n + m)

// heap
class Solution {
public:
    vector<long long> earliestActivationTimes(int n, vector<vector<int>>& edges, vector<int>& requiredSignals) {
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].emplace_back(e[1], e[2]);
        }
        vector<long long> result(n, -1);
        requiredSignals[0] = 1;
        using P = pair<int64_t, int>;
        priority_queue<P, vector<P>, greater<P>> min_heap;
        min_heap.emplace(0, 0);
        while (!empty(min_heap)) {
            const auto [t, u] = min_heap.top(); min_heap.pop();
            if (--requiredSignals[u]) {
                continue;
            }
            result[u] = t;
            for (const auto& [v, d] : adj[u]) {
                min_heap.emplace(t + d, v);
            }
        }
        return result;
    }
};
