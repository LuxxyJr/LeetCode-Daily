class Solution:
    def numIdenticalPairs(self, nums: list[int]) -> int:
        ans = 0
        count = Counter()
        for x in nums:
            ans += count[x]
            count[x] += 1
        return ans