#include <ranges>
namespace rview = std::ranges::views;

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) 
    {
        vector<int> output;
        output.resize(nums.size(), 1);

        int prefix = 1;
        for(auto [out, n] : rview::zip(output, nums))
        {
            out = prefix;
            prefix *= n;
        }

        int suffix = 1;
        for(auto [out, n] : rview::zip(
            output | rview::reverse, 
            nums | rview::reverse))
        {
            out *= suffix;
            suffix *= n;
        }

        return output;
    }
};
