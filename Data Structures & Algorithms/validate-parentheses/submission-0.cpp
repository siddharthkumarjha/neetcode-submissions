#include <utility>
using i16 = int16_t;

struct ParenCount
{
    const char paren;
    i16 paren_count;
};

[[gnu::always_inline]]
static auto make_paren_cnt(const char ch) -> ParenCount
{
    return ParenCount{.paren = ch, .paren_count = 1};
}

[[gnu::always_inline]]
static auto is_lparen(const char c) -> bool
{
    return (c == '(')
        || (c == '{')
        || (c == '[');
}

static auto is_pair_paren(const char lhs, const char rhs) -> bool
{
    auto rparen_to_lparen = [](const char ch) -> char
    {
        switch(ch)
        {
            case ')':
                return '(';
            case '}':
                return '{';
            case ']':
                return '[';
        }
        std::unreachable();
    };

    return lhs == rparen_to_lparen(rhs);
}

class Solution {
public:
    bool isValid(string s) 
    {
        std::stack<ParenCount> paren_stack;
        for(const char ch : s)
        {
            if (is_lparen(ch))
            {
                if (!paren_stack.empty() 
                    && paren_stack.top().paren == ch)
                    paren_stack.top().paren_count += 1;
                else
                    paren_stack.emplace(make_paren_cnt(ch));
            }
            else
            {
                if (!paren_stack.empty()
                    && is_pair_paren(
                        paren_stack.top().paren, ch))
                {
                    paren_stack.top().paren_count -= 1;
                    if (paren_stack.top().paren_count <= 0)
                        paren_stack.pop();
                }
                else
                {
                    return false;
                }
            }
        }

        if (paren_stack.empty())
            return true;
        else
            return false;
    }
};
