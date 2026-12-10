struct MinStackNode
{
    int elem;
    int min_elem;
};

class MinStack {
    std::vector<MinStackNode> st = {};
    
public:
    MinStack() {}
    
    void push(int val) 
    {
        int min_elem = st.empty() ? 
            INT32_MAX 
            : st.back().min_elem;
        min_elem = std::min(min_elem, val);
        
        st.emplace_back(MinStackNode{
            .elem = val,
            .min_elem = min_elem});
    }
    
    void pop() 
    {
        st.pop_back();        
    }
    
    int top() 
    {
        return st.back().elem;        
    }
    
    int getMin() 
    {
        return st.back().min_elem;
    }
};
