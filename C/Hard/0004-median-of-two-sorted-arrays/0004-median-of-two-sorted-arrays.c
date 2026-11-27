#include <limits.h>

double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size) {
    if (nums1Size > nums2Size) {
        return findMedianSortedArrays(nums2, nums2Size, nums1, nums1Size);
    }

    int lo = 0, hi = nums1Size;
    int half = (nums1Size + nums2Size + 1) >> 1;

    while (lo <= hi) {
        int i = (lo + hi) >> 1;
        int j = half - i;

        int a_left = (i == 0) ? INT_MIN : nums1[i - 1];
        int a_right = (i == nums1Size) ? INT_MAX : nums1[i];
        int b_left = (j == 0) ? INT_MIN : nums2[j - 1];
        int b_right = (j == nums2Size) ? INT_MAX : nums2[j];

        if (a_left <= b_right && b_left <= a_right) {
            int max_left = a_left > b_left ? a_left : b_left;
            if ((nums1Size + nums2Size) & 1) {
                return (double)max_left;
            }
            int min_right = a_right < b_right ? a_right : b_right;
            return (max_left + min_right) * 0.5;
        } else if (a_left > b_right) {
            hi = i - 1;
        } else {
            lo = i + 1;
        }
    }

    return 0.0;
}