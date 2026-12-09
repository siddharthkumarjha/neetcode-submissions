#include <ranges>

namespace rview = std::ranges::views;
using u16 = uint16_t;

class Solution 
{
public:
    vector<int> topKFrequent(vector<int>& nums, int k) 
    {
        constexpr auto offset = 1000;
        std::array<u16, (2 * offset) + 1> freq_arr = {};

        for (int const n : nums)
            freq_arr[n + offset] += 1;

        std::vector<int> freq_vals = freq_arr
            | rview::enumerate
            | rview::filter([](auto &&p) { return std::get<1>(p) != 0; })
            | rview::transform([](auto &&p) { return static_cast<int>(std::get<0>(p)); })
            | std::ranges::to<vector>();
        
        std::ranges::nth_element(
            freq_vals, freq_vals.begin() + k,
            std::greater{}, 
            [&freq_arr](const auto v) { return freq_arr[v]; });
        
        freq_vals.resize(k);
        for(int &v : freq_vals) v -= offset;
        return freq_vals;
    }
};
