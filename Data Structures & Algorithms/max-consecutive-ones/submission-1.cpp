#include <ranges>
#include <cstdint>
#include <algorithm>

namespace rview = std::ranges::views;
using u32 = uint32_t;

class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        u32 max_count = 0;
        for (const auto chunks : nums 
            | rview::chunk_by(std::equal_to{})
            | rview::filter([](auto &&subrange) { return subrange.front() == 1; }))
        {
            max_count = std::max<u32>(max_count, chunks.size());
        }
        return max_count;
    }
};