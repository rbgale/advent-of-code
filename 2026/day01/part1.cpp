import std;
import aoc;

namespace {

auto multiply_top_3(const std::vector<int>& numbers) {
    std::unordered_map<int, int> number_to_frequency{};
    for (int number : numbers)
        ++number_to_frequency[number];

    auto number_frequency_pairs = number_to_frequency | std::ranges::to<std::vector<std::pair<int, int>>>();
    std::ranges::partial_sort(
        number_frequency_pairs, number_frequency_pairs.begin() + 3, std::greater{}, &std::pair<int, int>::second
    );

    return number_frequency_pairs[0].first * number_frequency_pairs[1].first * number_frequency_pairs[2].first;
}

} // namespace

auto main() -> int {
    std::println("{}", multiply_top_3(aoc::parse_lines([](auto& line) -> int { return aoc::extract_number(line); })));
}
