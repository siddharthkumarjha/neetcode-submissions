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
        
        std::array<int, 'z' - 'a' + 1> freq = {};
        for (const auto [lhs, rhs] : rview::zip(s, t))
        {
            freq[lhs - 'a'] += 1;
            freq[rhs - 'a'] -= 1;
        }

        return std::ranges::all_of(freq, 
            [](int const f) -> bool {
                return f == 0;
            });
    }
};
