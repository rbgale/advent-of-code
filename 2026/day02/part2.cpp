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
const std::map<char, std::string> PREFERENCE_ORDERS{
    {'r', "rvbgyo"},
    {'o', "orvbgy"},
    {'y', "yorvbg"},
    {'g', "gyorvb"},
    {'b', "bgyorv"},
    {'v', "vbgyor"}
};

auto longest_ordering(std::string_view path, const std::map<char, std::string>& preference_orders) -> std::string {
    std::map<char, int> remaining_chars = [&] {
        std::map<char, int> character_counts{};
        for (char c : path)
            ++character_counts[c];
        return character_counts;
    }();

    char current{'r'};
    int num_chars_left{static_cast<int>(path.length())};
    std::string longest_path{};

    while (num_chars_left > 0) {
        for (char c : preference_orders.at(current)) {
            if (remaining_chars[c] > 0) {
                longest_path += c;
                remaining_chars[c]--;
                break;
            }
        }

        --num_chars_left;
    }

    return longest_path;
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
