#include <charconv>

class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        std::stack<int> rpn_stack;
        for (const auto &str_tok : tokens)
        {
            if(str_tok.size() == 1 && 
                !(str_tok[0] >= '0' && str_tok[0] <= '9'))
            {
                const int rhs = rpn_stack.top();
                rpn_stack.pop();
                const int lhs = rpn_stack.top();
                rpn_stack.pop();

                switch(str_tok[0])
                {
                    case '+':
                    {
                        rpn_stack.emplace(lhs + rhs);
                        break;
                    }
                    case '-':
                    {
                        rpn_stack.emplace(lhs - rhs);
                        break;
                    }
                    case '*':
                    {
                        rpn_stack.emplace(lhs * rhs);
                        break;
                    }
                    case '/':
                    {
                        rpn_stack.emplace(lhs / rhs);
                        break;
                    }
                    default:
                    {
                        __builtin_unreachable();
                    }
                }
            }
            else
            {
                int num = 0;
                const char *front = str_tok.data();
                const char *end = front + str_tok.size();
                std::from_chars(front, end, num);
                rpn_stack.emplace(num);
            }
        }
        return rpn_stack.top();
    }
};
