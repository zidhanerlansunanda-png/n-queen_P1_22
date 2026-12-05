#include "nqueens.h"

static void emit(int n, const unsigned* bits,
                 std::vector<std::vector<int>>& out) {
    out.emplace_back(n);
    std::vector<int>& result = out.back();

    for (int i = 0; i < n; ++i) {
        result[i] = __builtin_ctz(bits[i]);
    }
}

static void search(int n, int row, unsigned full,
                   unsigned cols, unsigned d1, unsigned d2,
                   unsigned* bits, const unsigned* allowed,
                   std::vector<std::vector<int>>& out) {
    if (row == n - 1) {
        unsigned avail = allowed[row] & ~(cols | d1 | d2) & full;

        while (avail) {
            unsigned b = avail & -avail;
            avail &= avail - 1u;

            bits[row] = b;
            emit(n, bits, out);
        }
        return;
    }

    unsigned avail = allowed[row] & ~(cols | d1 | d2) & full;

    while (avail) {
        unsigned b = avail & -avail;
        avail &= avail - 1u;

        bits[row] = b;

        search(n, row + 1, full,
               cols | b,
               (d1 | b) << 1,
               (d2 | b) >> 1,
               bits, allowed, out);
    }
}

std::vector<std::vector<int>> solvePreplaced(
    int n,
    const std::vector<std::pair<int, int>>& preplaced
) {
    std::vector<std::vector<int>> found;

    if (n <= 0 || n > 31) return found;

    int fixedCol[32];
    unsigned allowed[32];
    unsigned bits[32] = {};

    unsigned fixedCols = 0;
    unsigned long long diag1 = 0;
    unsigned long long diag2 = 0;

    unsigned full = (1u << n) - 1u;

    for (int r = 0; r < n; ++r) {
        fixedCol[r] = -1;
        allowed[r] = full;
    }

    for (size_t k = 0; k < preplaced.size(); ++k) {
        int r = preplaced[k].first;
        int c = preplaced[k].second;

        if (r < 0 || r >= n || c < 0 || c >= n) {
            return found;
        }

        if (fixedCol[r] >= 0) return found;

        unsigned b = 1u << c;
        unsigned long long db1 = 1ULL << (r - c + n - 1);
        unsigned long long db2 = 1ULL << (r + c);

        if ((fixedCols & b) || (diag1 & db1) || (diag2 & db2)) {
            return found;
        }

        fixedCol[r] = c;
        fixedCols |= b;
        diag1 |= db1;
        diag2 |= db2;
    }

    for (int r = 0; r < n; ++r) {
        if (fixedCol[r] >= 0) {
            allowed[r] = 1u << fixedCol[r];
        }
    }

    for (int pr = 0; pr < n; ++pr) {
        if (fixedCol[pr] < 0) continue;

        int pc = fixedCol[pr];

        for (int r = 0; r < n; ++r) {
            if (r == pr) continue;

            int d = r - pr;
            if (d < 0) d = -d;

            unsigned mask = 1u << pc;

            if (pc + d < n) {
                mask |= 1u << (pc + d);
            }

            if (pc - d >= 0) {
                mask |= 1u << (pc - d);
            }

            allowed[r] &= ~mask;
        }
    }

    search(n, 0, full, 0u, 0u, 0u,
           bits, allowed, found);

    return found;
}
