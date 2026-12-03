import std;
import aoc;

namespace {

const std::map<char, int> POSITIONS{
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};
const std::map<char, int> PREFERENCE_ORDERS{
    {'r', 0},
    {'v', 1},
    {'b', 2},
    {'g', 3},
    {'y', 4},
    {'o', 5}
};

auto longest_ordering(std::string path, const std::map<char, int>& preference_orders) -> std::string {
    std::ranges::sort(path, {}, [&](char c) {
        return preference_orders.at(c);
    });
    return path;
}

auto compute_distance(std::string_view path, const std::map<char, int>& positions) -> long long {
    long long travel_distance{0ll};
    char previous{'r'};

    for (char current : path) {
        int previous_position{positions.at(previous)};
        int current_position{positions.at(current)};
        if (current_position <= previous_position)
            current_position += 6;

        travel_distance += current_position - previous_position;
        previous = current;
    }

    return travel_distance;
}

}

auto main() -> int {
    std::println("{}", compute_distance(longest_ordering(aoc::read_multiline(), PREFERENCE_ORDERS), POSITIONS));
}
