class Solution {
public:
    bool isPalindrome(string s) {
        std::size_t left = 0;
        std::size_t right = s.size();

        while (left < right) {
            while (left < right &&
                   !std::isalnum(static_cast<unsigned char>(s[left]))) {
                ++left;
            }
            while (left < right &&
                   !std::isalnum(static_cast<unsigned char>(s[right - 1]))) {
                --right;
            }
        if (left < right) {
            const unsigned char leftChar =
                static_cast<unsigned char>(s[left]);
            const unsigned char rightChar =
                static_cast<unsigned char>(s[right - 1]); 
            if (std::tolower(leftChar) != tolower(rightChar)) {
            return false;
        }
        ++left;
        --right;            
            }    
        }
        return true;
    }
};