#include <ranges>
namespace rview = std::ranges::views;

using u16 = uint16_t;
using u32 = uint32_t;

/*
[0 0] [0 1] [0 2] || [1 0] [1 1] [1 2] || [2 0] [2 1] [2 2]
[0]    [1]   [2]      [3]    [4]   [5]     [6]   [7]   [8]
(box_row * 3) + col
*/
static auto get_box_idx(const u32 row, const u32 col) -> u32
{
    const u32 box_row = row / 3;
    const u32 box_col = col / 3;
    
    return (box_row) * 3 + box_col;
}

static auto is_empty_tile(const char ch) -> bool
{
    return ch == '.';
}

class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        std::array<u16, 9> rows = {}, cols = {}, boxes = {};
        for (const auto &[row_idx, row_vec] : 
                board | rview::enumerate)
        {
            for (const auto &[col_idx, ch] : 
                row_vec | rview::enumerate)
            {
                if (is_empty_tile(ch))
                    continue;
                
                u16 const bit = u16{1} << (ch - '1');
                u32 const box_idx = get_box_idx(
                    row_idx, col_idx);
                if (
                    (rows[row_idx] & bit) 
                    || (cols[col_idx] & bit)
                    || (boxes[box_idx] & bit)
                )
                    return false;

                rows[row_idx] |= bit;
                cols[col_idx] |= bit;
                boxes[box_idx] |= bit;
            }
        }
        return true;
    }
};
