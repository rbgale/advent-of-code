import std;
import aoc;

namespace {

auto count_squares(const std::vector<std::string>& grid) {
    int num_squares = 0;

    auto is_square = [&](int i, int j, int len) -> bool {
        return grid[i][j] == '#' && grid[i + len][j] == '#' && grid[i][j + len] == '#' && grid[i + len][j + len] == '#';
    };

    for (const auto& [i, row] : std::views::enumerate(grid))
        for (auto [j, c] : std::views::enumerate(row))
            for (int len = 1; len < std::min(row.size() - j, grid.size() - i); ++len)
                if (is_square(i, j, len))
                    ++num_squares;

    return num_squares;
}

} // namespace

auto main() -> int {
    std::println("{}", count_squares(aoc::read_lines()));
}
