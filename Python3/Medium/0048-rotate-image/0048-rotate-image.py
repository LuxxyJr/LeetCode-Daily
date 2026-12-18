class Solution:
    def rotate(self, matrix: list[list[int]]) -> None:
        matrix[:] = [list(row) for row in zip(*matrix[::-1])]
        """
        Do not return anything, modify matrix in-place instead.
        """
        