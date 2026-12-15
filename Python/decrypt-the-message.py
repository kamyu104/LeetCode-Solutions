# Time:  O(n)
# Space: O(1)

# string
class Solution(object):
    def decryptMessage(self, s):
        """
        :type s: str
        :rtype: str
        """
        result, curr = [], []
        l = d = 0
        for i in xrange(len(s)):
            if s[i] == '#':
                continue
            if not s[i].isdigit():
                result.append(s[i])
                l += 1
                continue
            d = d*10+int(s[i])
            if i+1 != len(s) and s[i+1] != ' ':
                continue
            for j in xrange(len(result)-l, len(result)):
                result[j] = chr(((ord(result[j])-ord('a'))-d)%26+ord('a'))
            l, d = -1, 0
        return "".join(result)


# Time:  O(n)
# Space: O(n)
# string
class Solution2(object):
    def decryptMessage(self, s):
        """
        :type s: str
        :rtype: str
        """
        def f(s):
            s, d = s.split('#')
            d = int(d)
            return "".join(chr(((ord(x)-ord('a'))-d)%26+ord('a')) for x in s)
    
        return " ".join(map(f, list(s.split())))
