class Solution {
public:
    int longestConsecutive(vector<int>& nums) 
    {
        std::unordered_set<int> hash_set{nums.begin(), nums.end()};

        int best = 0;

        for(const int n : nums)
        {
            if (hash_set.contains(n - 1))
                continue;
            
            int len = 1;
            while(hash_set.contains(n + len)) ++len;
            best = std::max(len, best);
        }

        return best;
    }
};
