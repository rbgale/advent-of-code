export module aoc;
import std;

namespace detail {

template<typename T>
concept numeric = std::integral<T> || std::floating_point<T>;

template<typename F, typename R>
using projected_range_element_result_t =
    std::remove_cvref_t<std::invoke_result_t<F&, std::ranges::range_reference_t<R>>>;

template<numeric T>
using wide_number_t = std::common_type_t<
    T, std::conditional_t<
           std::floating_point<T>, double, std::conditional_t<std::signed_integral<T>, long long, unsigned long long>>>;

template<typename F, typename R>
concept summable = std::ranges::input_range<R>
                   && std::invocable<F&, std::ranges::range_reference_t<R>>
                   && numeric<projected_range_element_result_t<F, R>>;

} // namespace detail

export namespace aoc {

[[nodiscard]] inline auto open_source_input(const std::source_location source) -> std::ifstream {
    const auto path{std::filesystem::path(source.file_name()).parent_path() / "input.txt"};
    std::ifstream f{path};

    if (!f)
        throw std::runtime_error(std::format("Unable to open '{}'.", path.string()));

    return f;
}

template<std::integral T, std::integral U>
    requires std::is_signed_v<T> ==
std::signed_integral<U> [[nodiscard]] auto modulo(const T dividend, const U modulus) -> std::common_type_t<T, U> {
    using V = std::common_type_t<T, U>;
    const V result = static_cast<V>(dividend) % static_cast<V>(modulus);
    return result < 0 ? result + static_cast<V>(modulus) : result;
}

[[nodiscard]] inline auto read_lines(std::istream&& f = open_source_input(std::source_location::current()))
    -> std::vector<std::string> {
    std::vector<std::string> lines{};
    std::string line{};

    while (std::getline(f, line))
        lines.push_back(line);

    return lines;
}

[[nodiscard]] inline auto read_multiline(std::istream&& f = open_source_input(std::source_location::current()))
    -> std::string {
    std::string s{};
    std::string line{};

    while (std::getline(f, line))
        s += line;

    return s;
}

[[nodiscard]] inline auto read_sections(std::istream&& f = open_source_input(std::source_location::current()))
    -> std::vector<std::vector<std::string>> {
    return read_lines(std::move(f))
           | std::views::split(std::string{})
           | std::ranges::to<std::vector<std::vector<std::string>>>();
}

template<typename F>
concept line_parser = std::move_constructible<F>
                      && std::regular_invocable<F&, std::string&&>
                      && !std::is_void_v<std::invoke_result_t<F&, std::string&&>>;

template<line_parser F = std::identity>
[[nodiscard]] auto parse_lines(F parse = {}, std::istream&& f = open_source_input(std::source_location::current())) {
    return read_lines(std::move(f))
           | std::views::as_rvalue
           | std::views::transform(std::move(parse))
           | std::ranges::to<std::vector>();
}

[[nodiscard]] inline auto split(std::string_view s, std::string_view delimiter) -> std::vector<std::string> {
    return s | std::views::split(delimiter) | std::ranges::to<std::vector<std::string>>();
}

[[nodiscard]] inline auto split(std::string_view s, char delimiter) -> std::vector<std::string> {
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

    if (std::is_signed_v<T> && start > 0 && s[start - 1] == '-' && (start == 1 || !std::isdigit(s[start - 2])))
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

template<std::ranges::input_range R, detail::summable<R> F = std::identity>
[[nodiscard]] constexpr auto sum(R&& container, F f = {}) {
    using T = detail::wide_number_t<detail::projected_range_element_result_t<F, R>>;
    return std::ranges::fold_left(container, T{}, [&f]<typename U>(T acc, U&& x) -> T {
        return acc + std::invoke(f, std::forward<U>(x));
    });
}

// hashing method is from boost::hash_combine
template<typename T>
auto hash_combine(std::size_t& seed, const T& val) -> void {
    seed ^= std::hash<T>{}(val) + 0x9e3779b97f4a7c15 + (seed << 6) + (seed >> 2);
}

template<typename T, typename U>
struct PairHash {
    std::size_t operator()(const std::pair<T, U>& p) const {
        std::size_t seed = 0;
        hash_combine(seed, p.first);
        hash_combine(seed, p.second);

        return seed;
    }
};

} // namespace aoc
