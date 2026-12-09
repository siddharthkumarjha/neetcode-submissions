#include <ranges>

using s16 = int16_t;
using u16 = uint16_t;

struct KV
{
    s16 num;
    u16 count;
};

namespace rview = std::ranges::views;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) 
    {
        std::ranges::sort(nums);
        std::vector<KV> freq_vector;
        for(const auto num_chunk : nums | rview::chunk_by(std::equal_to{}))
        {
            freq_vector.emplace_back(KV{
                .num = static_cast<s16>(num_chunk.front()), 
                .count = static_cast<u16>(num_chunk.size())});
        }
        std::ranges::sort(freq_vector, std::ranges::less{}, &KV::count);

        return freq_vector
            | rview::reverse
            | rview::take(k) 
            | rview::transform([](const KV p) 
                { return static_cast<int>(p.num); })
            | std::ranges::to<vector>();
    }
};
