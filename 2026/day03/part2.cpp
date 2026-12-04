import std;
import aoc;

namespace {

auto count_squares(const std::vector<std::string>& grid) {
    int num_squares = 0;

    auto is_square = [&](int i, int j, int len, int offset) -> bool {
        return grid[i][j] == '#' && grid[i + len][j - offset] == '#' && grid[i + offset][j + len] == '#'
               && grid[i + len + offset][j + len - offset] == '#';
    };

    for (const auto& [i, row] : std::views::enumerate(grid))
        for (auto [j, c] : std::views::enumerate(row))
            for (int len = 1; len < std::min(row.size() - j, grid.size() - i); ++len)
                for (int offset = 0; i + len + offset < grid.size() && offset <= j; ++offset)
                    if (is_square(i, j, len, offset))
                        ++num_squares;

    return num_squares;
}

} // namespace

auto main() -> int {
    std::println("{}", count_squares(aoc::read_lines()));
}
