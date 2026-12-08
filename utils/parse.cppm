export module aoc:parse;
import std;

export namespace aoc {

[[nodiscard]] constexpr auto split(std::string_view s, std::string_view delimiter) -> std::vector<std::string> {
    return s | std::views::split(delimiter) | std::ranges::to<std::vector<std::string>>();
}

[[nodiscard]] constexpr auto split(std::string_view s, char delimiter) -> std::vector<std::string> {
    return s | std::views::split(delimiter) | std::ranges::to<std::vector<std::string>>();
}

template<typename T>
concept parsable_number = requires(const char* p, T& v) { std::from_chars(p, p, v); };

template<parsable_number T = long long>
[[nodiscard]] auto try_extract_number(std::string_view s, std::size_t start = 0uz, std::size_t* end_pos = nullptr)
    -> std::optional<T> {
    start = s.find_first_of("0123456789", start);

    if (start == std::string_view::npos)
        return std::nullopt;

    const auto is_digit = [](char c) { return c >= '0' && c <= '9'; };

    if (std::is_signed_v<T> && start > 0 && s[start - 1] == '-' && (start == 1 || !is_digit(s[start - 2])))
        start -= 1;

    T value{};
    const auto [end_ptr, ec] = std::from_chars(s.data() + start, s.data() + s.size(), value);

    if (ec == std::errc::result_out_of_range)
        throw std::out_of_range(std::format("Number in string '{}' is out of range.", s));

    if (end_pos)
        *end_pos = static_cast<std::size_t>(end_ptr - s.data());

    return value;
}

template<parsable_number T = long long>
[[nodiscard]] auto extract_number(std::string_view s, std::size_t start = 0uz, std::size_t* end_pos = nullptr) -> T {
    if (auto number = try_extract_number<T>(s, start, end_pos))
        return *number;

    throw std::invalid_argument(std::format("No numbers found in string '{}'.", s));
}

template<parsable_number T = long long>
[[nodiscard]] auto extract_numbers(std::string_view s, std::size_t start = 0uz, std::size_t* end_pos = nullptr)
    -> std::vector<T> {
    std::vector<T> numbers{};

    while (auto maybe_number = try_extract_number<T>(s, start, &start))
        numbers.push_back(*maybe_number);

    if (end_pos)
        *end_pos = start;

    return numbers;
}

template<std::size_t N, parsable_number T = long long>
[[nodiscard]] auto extract_n_numbers(std::string_view s, std::size_t start = 0uz, std::size_t* end_pos = nullptr)
    -> std::array<T, N> {
    std::array<T, N> numbers{};

    for (auto& number : numbers) {
        auto maybe_number = try_extract_number<T>(s, start, &start);

        if (!maybe_number)
            throw std::invalid_argument(std::format("Expected {} numbers in '{}'.", N, s));

        number = *maybe_number;
    }

    if (end_pos)
        *end_pos = start;

    return numbers;
}

} // namespace aoc
