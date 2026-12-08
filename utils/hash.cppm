export module aoc:hash;
import std;

export namespace aoc {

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
