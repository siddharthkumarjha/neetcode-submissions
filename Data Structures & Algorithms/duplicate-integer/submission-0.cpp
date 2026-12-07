#include <ranges>
#include <print>
namespace rview = std::ranges::views;

class Solution 
{
public:
    bool hasDuplicate(vector<int>& nums) 
    {
        std::ranges::sort(nums);
        
        return std::ranges::distance(nums
            | rview::chunk_by(std::equal_to{})
            | rview::drop_while([](auto &&subrange) { return subrange.size() <= 1; })) >= 1;
    }
};