#include <bit>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

struct Block {
    int a;
    int b;
    std::uint64_t rook;
    std::bitset<128> bishop;
};

struct Search {
    std::vector<Block> blocks;
    std::vector<std::vector<std::size_t>> by_axis;
    std::vector<std::size_t> chosen;
    std::uint64_t examined = 0;
    static constexpr std::uint64_t budget = 2'000'000;

    bool fill(std::uint64_t remaining, std::bitset<128> used) {
        if (remaining == 0) return true;
        if (examined >= budget) return false;
        ++examined;

        std::size_t best_count = std::numeric_limits<std::size_t>::max();
        int best_axis = 0;
        for (std::uint64_t choices = remaining; choices != 0; choices &= choices - 1) {
            const int axis = std::countr_zero(choices);
            std::size_t count = 0;
            for (const auto index : by_axis[axis]) {
                const Block& b = blocks[index];
                if ((remaining & b.rook) == b.rook && (used & b.bishop).none()) {
                    ++count;
                    if (count >= best_count) break;
                }
            }
            if (count == 0) return false;
            if (count < best_count) {
                best_count = count;
                best_axis = axis;
                if (count == 1) break;
            }
        }

        for (const auto index : by_axis[best_axis]) {
            const Block& b = blocks[index];
            if ((remaining & b.rook) != b.rook || (used & b.bishop).any()) continue;
            chosen.push_back(index);
            if (fill(remaining ^ b.rook, used | b.bishop)) return true;
            chosen.pop_back();
            if (examined >= budget) return false;
        }
        return false;
    }
};

int main() {
    for (const int side : {40, 52, 61}) {
        Search search;
        search.by_axis.resize(side);
        for (int a = 1; a < side; ++a) {
            for (int b = a+1; a+b < side; ++b) {
                const std::uint64_t rook = (std::uint64_t{1} << a) |
                    (std::uint64_t{1} << b) | (std::uint64_t{1} << (a+b));
                std::bitset<128> bishop;
                bishop.set(b-a);
                bishop.set(2*a+b);
                bishop.set(a+2*b);
                for (const int v : {a, b, a+b}) search.by_axis[v].push_back(search.blocks.size());
                search.blocks.push_back({a,b,rook,bishop});
            }
        }
        const bool found = search.fill((std::uint64_t{1} << side)-2, {});
        std::cout << "side " << side << " nodes " << search.examined;
        if (found) {
            for (const auto index : search.chosen) {
                std::cout << ' ' << search.blocks[index].a << ',' << search.blocks[index].b;
            }
        } else {
            std::cout << (search.examined >= Search::budget ? " budget-reached" : " exhausted");
        }
        std::cout << std::endl;
    }
}
