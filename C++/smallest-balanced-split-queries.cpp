// Time:  O(n + 26^2 + q)
// Space: O(26^2)

// hash table, doubly linked list, precompute
class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries) {
        vector<int> first(26, -1), last(26, -1);
        for (int i = 0; i < size(s); ++i) {
            const auto& x = s[i] - 'a';
            if (first[x] == -1) {
                first[x] = i;
            }
            last[x] = i;
        }
        vector<pair<int, int>> events;
        for (int i = 0; i < size(s); ++i) {
            const auto& x = s[i] - 'a';
            if (first[x] == i) {
                events.emplace_back(i, x);
            }
            if (last[x] == i)  {
                events.emplace_back(i, x);
            }
        }
        vector<vector<int>> node(26);
        for (int j = 0; j < size(events); ++j) {
            node[events[j].second].emplace_back(j);
        }
        vector<vector<int>> lookup(26, vector<int>(26));
        for (int c = 0; c < 26; ++c) { 
            vector<int> arr(1, size(events));
            for (int j = 0; j < size(events); ++j) {
                if (events[j].second >= c) {
                    arr.emplace_back(j);
                }
            }
            vector<int> nxt(size(events) + 1, -1), prv(size(events) + 1, -1);
            for (int i = 0; i < size(arr); ++i) {
                const auto& p = arr[i], &q = arr[(i + 1) % size(arr)];
                nxt[p] = q; prv[q] = p;
            }
            int l = (size(arr) - 1) / 2;
            int curr = arr[l];
            for (int d = 25; d >= c; --d) {
                if (l) {
                    lookup[c][d] = events[nxt[curr]].first != events[curr].first ? events[curr].first : -1;
                }
                if (first[d] == -1) {
                    continue;
                }
                const auto& u = node[d][0], &v = node[d][1];
                const auto& k = (u <= curr) + (v <= curr);
                curr = k == 2 ? nxt[curr]
                     : k == 0 || curr == u ? prv[curr]
                     : curr;
                for (const auto& w : {u, v}) {
                    nxt[prv[w]] = nxt[w];
                    prv[nxt[w]] = prv[w];
                    nxt[w] = prv[w] = -1;
                }
                --l;
            }
        }
        vector<int> result;
        result.reserve(size(queries));
        for (const auto& q : queries) {
            result.emplace_back(lookup[q[0] - 'a'][q[1] - 'a']);
        }
        return result;
    }
};
