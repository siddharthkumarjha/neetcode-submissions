#include <ranges>
#include <vector>
#include <print>
#include <algorithm>
namespace rview = std::ranges::views;

template<typename T> struct std::formatter<std::vector<T>>
{
    template<typename FmtCtx>
    constexpr auto parse(FmtCtx &ctx) -> typename FmtCtx::iterator
    {
        return ctx.begin();
    }

    template<typename FmtCtx>
    auto format(const std::vector<T> &vec, FmtCtx &ctx) const -> typename FmtCtx::iterator
    {
        auto out = ctx.out();
        const char *sep = "";
        *out++ = '[';
        for(const auto &val : vec)
        {
            std::format_to(out, "{}{}", sep, val);
            sep = ", ";
        }
        *out++ = ']';
        return out;
    }
};

template <typename T1, typename T2> struct std::formatter<std::tuple<T1, T2>>
{
    using FmtType = std::tuple<T1, T2>;

    template<typename FmtCtx>
    constexpr auto parse(FmtCtx &ctx) -> typename FmtCtx::iterator
    {
        return ctx.begin();
    }
    
    template<typename FmtCtx>
    auto format(const FmtType &type, FmtCtx &ctx) const -> typename FmtCtx::iterator
    {
        return std::format_to(ctx.out(), "<{}, {}>", std::get<0>(type), std::get<1>(type));
    }
};

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        auto num_idx_vec = nums 
            | rview::enumerate 
            | std::ranges::to<vector>();
        std::ranges::sort(num_idx_vec, [](auto &&lhs, auto &&rhs) -> bool {
            return std::get<1>(lhs) < std::get<1>(rhs);
        });

        // std::println("vec := {}, num_vec := {}", nums, num_idx_vec);
        for(auto cur = num_idx_vec.begin(); cur != num_idx_vec.end(); ++cur)
        {
            const auto [idx, val] = *cur;
            const auto rem = target - val;
            auto it = std::ranges::lower_bound(
                std::next(cur), num_idx_vec.end(), rem, 
                std::ranges::less{}, 
                [](auto &&tup) { return std::get<1>(tup); });
            
            if(it != num_idx_vec.end() && std::get<1>(*it) == rem)
            {
                std::vector ret = {static_cast<int>(idx), static_cast<int>(std::get<0>(*it))};
                if (ret[0] > ret[1])
                    std::swap(ret[0], ret[1]);
                
                return ret;
            }
        }
        return {};
    }
};
