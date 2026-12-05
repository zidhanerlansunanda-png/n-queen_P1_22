#include "nqueens.h"
#include <array>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

using namespace std;

using Bits = array<uint64_t, 3>;
using Board = vector<pair<int, int>>;

struct WalledSolver {
    int n = 0;
    int total = 0;
    int words = 0;
    int bestSize = -1;

    Bits compatible[144] = {};
    int current[144] = {};
    int currentSize = 0;

    vector<Board> solutions;

    inline bool any(const Bits& b) const {
        return b[0] ||
               (words > 1 && b[1]) ||
               (words > 2 && b[2]);
    }

    inline int first(const Bits& b) const {
        if (b[0])
            return __builtin_ctzll(b[0]);

        if (words > 1 && b[1])
            return 64 + __builtin_ctzll(b[1]);

        if (words > 2 && b[2])
            return 128 + __builtin_ctzll(b[2]);

        return -1;
    }

    void save() {
        if (currentSize < bestSize)
            return;

        if (currentSize > bestSize) {
            bestSize = currentSize;
            solutions.clear();
        }

        Board board;
        board.reserve(currentSize);

        for (int i = 0; i < currentSize; ++i) {
            int id = current[i];
            board.emplace_back(id / n, id % n);
        }

        solutions.push_back(std::move(board));
    }

    void expand(Bits available) {
        if (!any(available)) {
            save();
            return;
        }

        uint8_t order[144];
        uint8_t bound[144];

        int count = 0;
        int color = 0;

        Bits uncolored = available;

        // Greedy coloring untuk batas atas ukuran clique.
        while (any(uncolored)) {
            ++color;
            Bits independent = uncolored;

            while (any(independent)) {
                int v = first(independent);
                int w = v >> 6;
                uint64_t bit = 1ULL << (v & 63);

                uncolored[w] &= ~bit;
                independent[w] &= ~bit;

                const Bits& adj = compatible[v];

                independent[0] &= ~adj[0];

                if (words > 1)
                    independent[1] &= ~adj[1];

                if (words > 2)
                    independent[2] &= ~adj[2];

                order[count] = static_cast<uint8_t>(v);
                bound[count] = static_cast<uint8_t>(color);
                ++count;
            }
        }

        Bits remaining = available;

        for (int i = count - 1; i >= 0; --i) {
            if (currentSize + bound[i] < bestSize)
                return;

            int v = order[i];
            int w = v >> 6;
            uint64_t bit = 1ULL << (v & 63);

            if (!(remaining[w] & bit))
                continue;

            const Bits& adj = compatible[v];

            Bits next = {
                remaining[0] & adj[0],
                remaining[1] & adj[1],
                remaining[2] & adj[2]
            };

            current[currentSize++] = v;
            expand(next);
            --currentSize;

            remaining[w] &= ~bit;
        }
    }

    void build(const vector<string>& grid) {
        static const int dr[8] = {
            -1, -1, -1, 0, 0, 1, 1, 1
        };

        static const int dc[8] = {
            -1, 0, 1, -1, 1, -1, 0, 1
        };

        Bits candidates = {};

        // Semua sel selain W menjadi kandidat posisi ratu.
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] != 'W') {
                    int id = r * n + c;
                    candidates[id >> 6] |=
                        1ULL << (id & 63);
                }
            }
        }

        // Bangun relasi kompatibilitas antar-sel.
        for (int id = 0; id < total; ++id) {
            int r = id / n;
            int c = id % n;
            int w = id >> 6;

            uint64_t self = 1ULL << (id & 63);

            if (!(candidates[w] & self))
                continue;

            compatible[id] = candidates;
            compatible[id][w] &= ~self;

            // Telusuri delapan arah sampai batas papan atau dinding.
            for (int d = 0; d < 8; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                while (nr >= 0 && nr < n &&
                       nc >= 0 && nc < n) {

                    if (grid[nr][nc] == 'W')
                        break;

                    int other = nr * n + nc;

                    compatible[id][other >> 6] &=
                        ~(1ULL << (other & 63));

                    nr += dr[d];
                    nc += dc[d];
                }
            }
        }

        expand(candidates);
    }
};

vector<vector<pair<int, int>>> solveWalled(
    int n, const vector<string>& grid
) {
    if (n <= 0 || n > 12 ||
        grid.size() != static_cast<size_t>(n))
        return {};

    for (const auto& row : grid) {
        if (row.size() != static_cast<size_t>(n))
            return {};
    }

    WalledSolver solver;

    solver.n = n;
    solver.total = n * n;
    solver.words = (solver.total + 63) / 64;

    solver.build(grid);

    return std::move(solver.solutions);
}