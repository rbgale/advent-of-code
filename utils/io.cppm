export module aoc:io;
import std;

export namespace aoc {

[[nodiscard]] inline auto open_source_input(const std::source_location source) -> std::ifstream {
    const auto path{std::filesystem::path(source.file_name()).parent_path() / "input.txt"};
    std::ifstream f{path};

    if (!f)
        throw std::runtime_error(std::format("Unable to open '{}'.", path.string()));

    return f;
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

} // namespace aoc
