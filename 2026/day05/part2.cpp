import std;
import aoc;

namespace {

using Button = std::function<long long(long long)>;

auto parse_buttons(const std::string& line) -> std::vector<Button> {
    std::vector<Button> buttons{};

    auto trim_brackets = [](auto b) { return std::string_view{b}.substr(1, b.size() - 2); };

    for (auto button : line | std::views::split(' ') | std::views::transform(trim_brackets)) {
        if (button == "oct") {
            buttons.emplace_back([](long long value) { return aoc::extract_number(std::format("{:o}", value)); });
        } else if (button == "bksp") {
            buttons.emplace_back([](long long value) { return value / 10; });
        } else if (button.substr(1, 2) == "->") {
            char to_replace{button[0]};
            char replacement{button[3]};
            buttons.emplace_back([to_replace, replacement](long long value) {
                std::string value_string = std::to_string(value);
                std::ranges::replace(value_string, to_replace, replacement);

                return aoc::extract_number(value_string);
            });
        } else {
            int digit{button[button.size() - 1] - '0'};

            if (button[0] == '*') {
                buttons.emplace_back([digit](long long value) { return value * digit; });
            } else if (button[0] == '/') {
                buttons.emplace_back([digit](long long value) { return value / digit; });
            } else {
                buttons.emplace_back([digit](long long value) { return value * 10 + digit; });
            }
        }
    }

    return buttons;
}

auto get_distinct_numbers(const std::vector<Button>& buttons) -> std::set<long long> {
    std::set<long long> distinct_numbers{};
    std::deque to_press{0ll};

    while (!to_press.empty()) {
        long long current{to_press.front()};
        to_press.pop_front();

        for (const auto& button : buttons) {
            long long press{button(current)};

            if (press > 9999) continue;

            if (!distinct_numbers.contains(press)) {
                distinct_numbers.insert(press);
                to_press.push_front(press);
            }

        }

    }

    return distinct_numbers;
}

} // namespace

auto main() -> int {
    std::println("{}", aoc::sum(get_distinct_numbers(parse_buttons(aoc::read_multiline()))));
}
