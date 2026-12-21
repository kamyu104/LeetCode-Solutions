# Time:  O(n + 26^2 + q)
# Space: O(26^2)

# hash table, doubly linked list, precompute
class Solution(object):
    def balancedSplits(self, s, queries):
        """
        :type s: str
        :type queries: List[str]
        :rtype: List[int]
        """
        first, last = [-1]*26, [-1]*26
        for i, x in enumerate(s):
            if first[ord(x)-ord('a')] == -1:
                first[ord(x)-ord('a')] = i
            last[ord(x)-ord('a')] = i
        events = []
        for i, x in enumerate(s):
            if first[ord(x)-ord('a')] == i:
                events.append((i, ord(x)-ord('a')))
            if last[ord(x)-ord('a')] == i:
                events.append((i, ord(x)-ord('a')))
        node = [[] for _ in xrange(26)] 
        for j, (_, x) in enumerate(events):
            node[x].append(j)
        lookup = [[0]*26 for _ in xrange(26)] 
        for c in xrange(26):
            arr = [len(events)]+[i for i in xrange(len(events)) if events[i][1] >= c]
            nxt, prv = [-1]*(len(events)+1), [-1]*(len(events)+1)
            for i in xrange(len(arr)):
                nxt[arr[i]], prv[arr[(i+1)%len(arr)]] = arr[(i+1)%len(arr)], arr[i]
            l = (len(arr)-1)//2
            curr = arr[l]
            for d in reversed(xrange(c, 26)):
                if l:
                    lookup[c][d] = events[curr][0] if events[nxt[curr]][0] != events[curr][0] else -1
                if first[d] == -1:
                    continue
                u, v = node[d]
                k = (u <= curr)+(v <= curr)
                curr = nxt[curr] if k == 2 else prv[curr] if k == 0 or curr == u else curr
                for w in (u, v):
                    nxt[prv[w]], prv[nxt[w]] = nxt[w], prv[w]
                    nxt[w] = prv[w] = -1
                l -= 1
        return [lookup[ord(q[0])-ord('a')][ord(q[1])-ord('a')] for q in queries] 
