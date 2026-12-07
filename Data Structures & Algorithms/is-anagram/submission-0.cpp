#include <ranges>
#include <algorithm>
#include <tuple>
namespace rview = std::ranges::views;

class Solution 
{
public:
    bool isAnagram(string s, string t) 
    {
        if (s.size() != t.size())
            return false;
        
        std::ranges::sort(s);
        std::ranges::sort(t);

        return std::ranges::distance(rview::zip(s, t)
            | rview::drop_while([](auto &&str_pair) { return std::get<0>(str_pair) == std::get<1>(str_pair); })
        ) == 0;
    }
};
