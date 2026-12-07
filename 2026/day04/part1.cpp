import std;
import aoc;

namespace {

auto min_periodicity(std::string_view barcode) -> std::size_t {
    auto valid_congruence_class = [&](std::size_t period, std::size_t offset) {
        char congruence_class_representative{'?'};

        for (std::size_t i{offset}; i < barcode.size(); i += period) {
            if (barcode[i] == '?') continue;

            if (congruence_class_representative == '?')
                congruence_class_representative = barcode[i];
            else if (barcode[i] != congruence_class_representative)
                return false;
        }

        return true;
    };

    for (std::size_t period{1uz}; period < barcode.size(); ++period) {
        bool is_periodic{true};
        for (std::size_t offset{0uz}; is_periodic && offset < period; ++offset)
            if (!valid_congruence_class(period, offset))
                is_periodic = false;

        if (is_periodic)
            return period;
    }

    return barcode.size();
}

} // namespace

auto main() -> int {
    std::println("{}", aoc::sum(aoc::read_lines(), min_periodicity));
}
