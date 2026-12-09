#include <ranges>
#include <print>
namespace rview = std::ranges::views;

class Solution {
public:
    static constexpr char kDelim = -127;

    string encode(vector<string>& strs) 
    {
        std::string res;
        for(const auto &str : strs)
        {
            res += str;
            res.push_back(kDelim);
        }

        return res; 
    }

    vector<string> decode(string s) 
    {
        auto vec = s 
        | rview::split(kDelim) 
        | rview::transform([](auto &&subrange) -> std::string {
            return std::string{subrange.data(), subrange.size()};
        }) 
        | std::ranges::to<vector>();

        if (vec.empty() == false)
            vec.pop_back();
        
        return vec;
    }
};
