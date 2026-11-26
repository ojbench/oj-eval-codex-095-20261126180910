#include "src.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <sstream>
#include <vector>

int main() {
    std::mt19937 random(2424);
    for (int n = 0; n <= 100; ++n) {
        std::vector<int> a(n), b(n), input(n);
        std::iota(a.begin(), a.end(), 0);
        std::iota(b.begin(), b.end(), 0);
        std::iota(input.begin(), input.end(), 100);
        for (int trial = 0; trial < 30; ++trial) {
            std::shuffle(a.begin(), a.end(), random);
            std::shuffle(b.begin(), b.end(), random);
            Permutation p(a.data(), n), q(b.data(), n);
            auto sequential = input;
            p.apply(sequential.data());
            for (int i = 0; i < n; ++i) assert(sequential[i] == input[a[i]]);
            p.inverse().apply(sequential.data());
            assert(sequential == input);
            p.apply(sequential.data());
            q.apply(sequential.data());
            auto composed = input;
            (p * q).apply(composed.data());
            assert(sequential == composed);

            Permutation copied(p), assigned(0);
            assigned = p;
            assigned = assigned;
            p = q;
            for (int i = 0; i < n; ++i) {
                assert(copied.mapping[i] == a[i]);
                assert(assigned.mapping[i] == a[i]);
            }
            Permutation moved(std::move(copied));
            assigned = std::move(moved);

            const int k = n == 0 ? 0 : trial % (n + 1);
            Cycle cycle(a.data(), k), copy(cycle), other(nullptr, 0);
            other = cycle;
            other = other;
            cycle = Cycle(nullptr, 0);
            auto direct = input;
            copy.apply(direct.data(), n);
            auto converted = input;
            other.toPermutation(n).apply(converted.data());
            assert(direct == converted);
            for (int i = 0; i < k; ++i) assert(direct[a[i]] == input[a[(i + 1) % k]]);
            Cycle moved_cycle(std::move(copy));
            other = std::move(moved_cycle);

            Transposition identity;
            identity.apply(direct.data(), n);
            assert(direct == converted);
            if (n > 0) {
                Transposition swap(0, n - 1);
                swap.apply(direct.data(), n);
                swap.toPermutation(n).apply(converted.data());
                assert(direct == converted);
            }
        }
    }
    std::ostringstream output;
    output << Permutation(3) << Transposition() << Cycle(nullptr, 0);
    assert(output.str() == "[0 1 2]{0 0}{}");
}
