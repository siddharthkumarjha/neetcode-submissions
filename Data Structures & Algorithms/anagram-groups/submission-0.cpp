#include <ranges>
namespace rview = std::ranges::views;
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        std::map<std::array<uint32_t, 'z' - 'a' + 1>, std::vector<uint32_t>> freq_map;
        auto to_sv = [](std::string const &str) -> std::string_view { return str; };

        for (auto const [idx, str] : strs | rview::transform(to_sv) | rview::enumerate)
        {
            std::array<uint32_t, 'z' - 'a' + 1> freq_arr = {};
            for(const char c : str)
                freq_arr[c - 'a'] += 1;
            
            auto [insert_it, inserted] = freq_map.try_emplace(freq_arr);
            insert_it->second.emplace_back(idx);
        }

        std::vector<std::vector<std::string>> return_vec;
        for(const auto &[key, idx_vec] : freq_map)
        {
            auto &vec = return_vec.emplace_back();
            for (const auto idx : idx_vec)
                vec.emplace_back(strs[idx]);
        }
        return return_vec;
    }
};
