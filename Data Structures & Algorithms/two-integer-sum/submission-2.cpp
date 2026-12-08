#include <ranges>
#include <vector>
#include <algorithm>
namespace rview = std::ranges::views;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        auto num_idx_vec = nums 
            | rview::enumerate 
            | std::ranges::to<vector>();
        
        auto val = [](auto &&tup) { return std::get<1>(tup); };
        std::ranges::sort(num_idx_vec, std::ranges::less{}, val);
        
        auto lo_itr = num_idx_vec.begin();
        auto hi_itr = std::prev(num_idx_vec.end());
        while (lo_itr < hi_itr)
        {
            const auto sum = val(*lo_itr) + val(*hi_itr);
            if (sum == target)
            {
                auto [idx_lo, idx_hi] = std::minmax(std::get<0>(*lo_itr), std::get<0>(*hi_itr));
                return {static_cast<int>(idx_lo), static_cast<int>(idx_hi)};
            }

            if (sum < target) ++lo_itr;
            else --hi_itr;
        }
        return {};
    }
};
