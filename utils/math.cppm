export module aoc:math;
import std;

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

export namespace aoc {

template<std::integral T, std::integral U>
    requires(std::is_signed_v<T> == std::is_signed_v<U>)
[[nodiscard]] constexpr auto modulo(const T dividend, const U modulus) -> std::common_type_t<T, U> {
    using V = std::common_type_t<T, U>;
    const V result = static_cast<V>(dividend) % static_cast<V>(modulus);
    return result < 0 ? result + static_cast<V>(modulus) : result;
}

template<std::ranges::input_range R, summable<R> F = std::identity>
[[nodiscard]] constexpr auto sum(R&& container, F f = {}) {
    using T = wide_number_t<projected_range_element_result_t<F, R>>;
    return std::ranges::fold_left(container, T{}, [&f]<typename U>(T acc, U&& x) -> T {
        return acc + std::invoke(f, std::forward<U>(x));
    });
}

} // namespace aoc
