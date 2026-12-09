[[gnu::always_inline]]
static auto is_alnum(const char ch) -> bool
{
    return (ch >= 'A' && ch <= 'Z') 
        || (ch >= 'a' && ch <= 'z')
        || (ch >= '0' && ch <= '9');
}

[[gnu::always_inline]]
static auto is_same_ignore_case(const char lhs, const char rhs) -> bool
{
    auto to_lower = [](const char ch) -> char {
        return (ch >= 'A' && ch <= 'Z') ? (ch + 32) : ch;
    };
    return to_lower(lhs) == to_lower(rhs);
}

class Solution {
public:
    bool isPalindrome(string s) {
        auto front_it = s.begin();
        auto back_it = std::prev(s.end());

        while(front_it < back_it)
        {
            while(front_it < back_it && !is_alnum(*front_it))
                ++front_it;

            while(front_it < back_it && !is_alnum(*back_it))
                --back_it;
            
            if ((front_it < back_it)
                && !is_same_ignore_case(*front_it, *back_it))
                return false;
            
            ++front_it;
            --back_it;
        }
        return true;
    }
};
