#include <algorithm>
#include <random>
#include <bit>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

struct Block {
    int a;
    int b;
    std::bitset<128> rook;
    std::bitset<256> bishop;
};

struct Search {
    std::vector<Block> blocks;
    std::vector<std::vector<std::size_t>> by_axis;
    std::vector<std::size_t> chosen;
    std::uint64_t examined = 0;
    static constexpr std::uint64_t budget = 300'000;

    bool fill(std::bitset<128> remaining, std::bitset<256> used) {
        if (remaining.none()) return true;
        if (examined >= budget) return false;
        ++examined;

        std::size_t best_count = std::numeric_limits<std::size_t>::max();
        int best_axis = 0;
        for (int axis = 1; axis < static_cast<int>(by_axis.size()); ++axis) {
            if (!remaining.test(axis)) continue;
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
    for (unsigned seed = 0; seed <= 4; ++seed) {
        for (const int side : {73, 76, 85, 88, 97, 100}) {
            if (seed != 0 && side == 73) continue;
            Search search;
            search.by_axis.resize(side);
            for (int a = 1; a < side; ++a) {
                for (int b = a+1; a+b < side; ++b) {
                    std::bitset<128> rook;
                    rook.set(a); rook.set(b); rook.set(a+b);
                    std::bitset<256> bishop;
                    bishop.set(b-a);
                    bishop.set(2*a+b);
                    bishop.set(a+2*b);
                    for (const int v : {a, b, a+b}) search.by_axis[v].push_back(search.blocks.size());
                    search.blocks.push_back({a,b,rook,bishop});
                }
            }
            std::bitset<128> remaining;
            for (int axis=1; axis<side; ++axis) remaining.set(axis);
            std::mt19937 rng(seed);
            if (seed != 0) {
                for (auto& v : search.by_axis) std::shuffle(v.begin(), v.end(), rng);
            }
            const bool found = search.fill(remaining, {});
            std::cout << "seed " << seed << " side " << side << " nodes " << search.examined;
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
}
