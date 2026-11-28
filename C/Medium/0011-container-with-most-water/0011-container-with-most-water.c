int maxArea(int* height, int heightSize) {
    int l = 0, r = heightSize - 1;
    int best = 0;

    while (l < r) {
        int hl = height[l];
        int hr = height[r];
        int w = r - l;
        int area;

        if (hl < hr) {
            area = hl * w;
            if (area > best) best = area;
            while (l < r && height[l] <= hl) l++;
        } else {
            area = hr * w;
            if (area > best) best = area;
            while (l < r && height[r] <= hr) r--;
        }
    }

    return best;
}