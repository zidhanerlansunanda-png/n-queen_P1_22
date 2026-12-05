#include "nqueens.h"
#include <cstdint>
#include <utility>
#include <vector>

using namespace std;

static void dfsPreplaced(
    int n, int row, uint32_t full,
    uint32_t cols, uint32_t left, uint32_t right,
    const int* fixedCol, const uint32_t* forbidden,
    int* placement, vector<vector<int>>& solutions
) {
    if (row == n) {
        solutions.emplace_back(placement, placement + n);
        return;
    }

    uint32_t blocked = cols | left | right | forbidden[row];

    if (fixedCol[row] >= 0) {
        uint32_t bit = 1u << fixedCol[row];

        if (blocked & bit)
            return;

        placement[row] = fixedCol[row];

        dfsPreplaced(
            n, row + 1, full,
            cols | bit,
            ((left | bit) << 1) & full,
            (right | bit) >> 1,
            fixedCol, forbidden, placement, solutions
        );
        return;
    }

    uint32_t available = full & ~blocked;

    while (available) {
        uint32_t bit = available & -available;
        available &= available - 1u;

        placement[row] = __builtin_ctz(bit);

        dfsPreplaced(
            n, row + 1, full,
            cols | bit,
            ((left | bit) << 1) & full,
            (right | bit) >> 1,
            fixedCol, forbidden, placement, solutions
        );
    }
}

vector<vector<int>> solvePreplaced(
    int n, const vector<pair<int, int>>& preplaced
) {
    vector<vector<int>> solutions;

    if (n <= 0 || n > 12)
        return solutions;

    const uint32_t full = (1u << n) - 1u;

    int fixedCol[12];
    uint32_t forbidden[12] = {};
    int placement[12];

    for (int r = 0; r < n; ++r)
        fixedCol[r] = -1;

    for (const auto& q : preplaced) {
        int r = q.first;
        int c = q.second;

        if (r < 0 || r >= n || c < 0 || c >= n)
            return solutions;

        if (fixedCol[r] != -1)
            return solutions;

        fixedCol[r] = c;
    }

    // Validasi konflik antar-ratu yang sudah ditempatkan.
    for (int r1 = 0; r1 < n; ++r1) {
        if (fixedCol[r1] < 0)
            continue;

        for (int r2 = r1 + 1; r2 < n; ++r2) {
            if (fixedCol[r2] < 0)
                continue;

            int dc = fixedCol[r2] - fixedCol[r1];
            int dr = r2 - r1;

            if (dc == 0 || dc == dr || dc == -dr)
                return solutions;
        }
    }

    // Hitung posisi yang dilarang oleh ratu tetap.
    for (int r = 0; r < n; ++r) {
        if (fixedCol[r] < 0)
            continue;

        int c = fixedCol[r];

        for (int row = 0; row < n; ++row) {
            if (row == r)
                continue;

            int d = row > r ? row - r : r - row;

            forbidden[row] |= 1u << c;

            if (c + d < n)
                forbidden[row] |= 1u << (c + d);

            if (c - d >= 0)
                forbidden[row] |= 1u << (c - d);
        }
    }

    dfsPreplaced(
        n, 0, full,
        0u, 0u, 0u,
        fixedCol, forbidden,
        placement, solutions
    );

    return solutions;
}