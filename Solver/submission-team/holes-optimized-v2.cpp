
#include "nqueens.h"
#include <cstdint>
#include <vector>

using namespace std;

struct HolesSearch {
    int n;
    uint32_t full;
    uint32_t allowed[12];
    int pos[12];
    vector<vector<int>> ans;

    void save(bool mirror = false) {
        ans.emplace_back(pos, pos + n);

        if (mirror) {
            ans.emplace_back(n);
            auto& v = ans.back();

            for (int r = 0; r < n; ++r)
                v[r] = n - 1 - pos[r];
        }
    }

    void normalDFS(
        int row,
        uint32_t cols,
        uint32_t d1,
        uint32_t d2,
        bool mirror
    ) {
        if (row == n) {
            save(mirror);
            return;
        }

        uint32_t avail = full & ~(cols | d1 | d2);

        while (avail) {
            uint32_t bit = avail & -avail;
            avail ^= bit;

            pos[row] = __builtin_ctz(bit);

            normalDFS(
                row + 1,
                cols | bit,
                ((d1 | bit) << 1) & full,
                (d2 | bit) >> 1,
                mirror
            );
        }
    }

    void search(
        uint32_t remaining,
        uint32_t cols,
        uint32_t diag1,
        uint32_t diag2
    ) {
        if (!remaining) {
            save();
            return;
        }

        uint32_t candidates[12] = {};
        uint32_t scan = remaining;
        uint32_t unionCols = 0;

        int bestRow = -1;
        int bestCount = 13;
        uint32_t bestMask = 0;

        while (scan) {
            uint32_t rb = scan & -scan;
            scan ^= rb;

            int r = __builtin_ctz(rb);

            uint32_t blocked =
                cols |
                (diag1 >> r) |
                (diag2 >> (n - 1 - r));

            uint32_t avail = allowed[r] & ~blocked;

            if (!avail)
                return;

            candidates[r] = avail;
            unionCols |= avail;

            int count = __builtin_popcount(avail);

            if (count < bestCount) {
                bestCount = count;
                bestRow = r;
                bestMask = avail;
            }
        }

        if ((cols | unionCols) != full)
            return;

        if (bestCount == 1) {
            int c = __builtin_ctz(bestMask);

            pos[bestRow] = c;

            search(
                remaining & ~(1u << bestRow),
                cols | bestMask,
                diag1 | (1u << (bestRow + c)),
                diag2 | (1u << (c - bestRow + n - 1))
            );
            return;
        }

        uint32_t next = remaining & ~(1u << bestRow);

        while (bestMask) {
            uint32_t bit = bestMask & -bestMask;
            bestMask ^= bit;

            int c = __builtin_ctz(bit);
            pos[bestRow] = c;

            search(
                next,
                cols | bit,
                diag1 | (1u << (bestRow + c)),
                diag2 | (1u << (c - bestRow + n - 1))
            );
        }
    }
};

vector<vector<int>> solveHoles(
    int n,
    const vector<string>& grid
) {
    vector<vector<int>> empty;

    if (n < 1 || n > 12 ||
        static_cast<int>(grid.size()) != n)
        return empty;

    HolesSearch s;
    s.n = n;
    s.full = (1u << n) - 1u;

    if (n == 1) {
        if (grid[0] == ".")
            empty.push_back({0});
        return empty;
    }

    bool hasHole = false;

    for (int r = 0; r < n; ++r) {
        if (static_cast<int>(grid[r].size()) != n)
            return empty;

        uint32_t mask = 0;

        for (int c = 0; c < n; ++c) {
            if (grid[r][c] == '.') {
                mask |= 1u << c;
            } else if (grid[r][c] == 'H') {
                hasHole = true;
            } else {
                return empty;
            }
        }

        if (!mask)
            return empty;

        s.allowed[r] = mask;
    }

    static const int maxCount[13] = {
        0, 1, 0, 0, 2, 10, 4,
        40, 92, 352, 724, 2680, 14200
    };

    s.ans.reserve(maxCount[n]);

    if (!hasHole) {
        int half = n / 2;

        for (int c = 0; c < half; ++c) {
            uint32_t bit = 1u << c;
            s.pos[0] = c;

            s.normalDFS(
                1,
                bit,
                (bit << 1) & s.full,
                bit >> 1,
                true
            );
        }

        if (n & 1) {
            int c = half;
            uint32_t bit = 1u << c;
            s.pos[0] = c;

            s.normalDFS(
                1,
                bit,
                (bit << 1) & s.full,
                bit >> 1,
                false
            );
        }
    } else {
        s.search(s.full, 0u, 0u, 0u);
    }

    return s.ans;
}
