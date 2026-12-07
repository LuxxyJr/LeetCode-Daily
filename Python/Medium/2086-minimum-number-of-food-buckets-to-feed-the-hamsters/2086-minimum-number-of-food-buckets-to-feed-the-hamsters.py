class Solution:
    def minimumBuckets(self, hamsters):
        s = list(hamsters)
        n = len(s)
        buckets = 0

        for i in range(n):
            if s[i] == "H":
                if i > 0 and s[i - 1] == "F":
                    continue
                if i + 1 < n and s[i + 1] == ".":
                    s[i + 1] = "F"
                    buckets += 1
                elif i > 0 and s[i - 1] == ".":
                    buckets += 1
                else:
                    return -1

        return buckets