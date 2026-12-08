class Solution {
public:
    std::string reverseVowels(std::string s) {
        std::size_t left = 0;
        std::size_t right = s.size();

        while (left < right) {
            while (left < right && !isVowel(s[left])) {
                ++left;
            }
            while (left < right && !isVowel(s[right - 1])) {
                --right;
            }
            if (left < right) {
                std::swap(s[left], s[right - 1]);
                ++left;
                --right;
            }
        }

        return s;
    }

private:
    static bool isVowel(char c) {
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
               c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
    }
};      