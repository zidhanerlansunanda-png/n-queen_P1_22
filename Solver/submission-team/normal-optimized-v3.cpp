#include <vector>
#include "nqueens.h"

static bool lexLess(const int* x, const int* y, int n, bool* equal) {
  for (int i = 0; i < n; i++) {
    if (x[i] != y[i]) {
      *equal = false;
      return x[i] < y[i];
    }
  }
  *equal = true;
  return false;
}

static void emitOrbit(int n, const int* s, std::vector<std::vector<int>>& out) {
  int im[8][12];
  for (int r = 0; r < n; r++) {
    int c = s[r];
    im[0][r] = c;
    im[1][c] = n - 1 - r;
    im[2][n - 1 - r] = n - 1 - c;
    im[3][n - 1 - c] = r;
    im[4][r] = n - 1 - c;
    im[5][n - 1 - r] = c;
    im[6][c] = r;
    im[7][n - 1 - c] = n - 1 - r;
  }
  bool symmetric = false;
  for (int k = 1; k < 8; k++) {
    bool eq;
    if (lexLess(im[k], im[0], n, &eq)) return;
    if (eq) symmetric = true;
  }
  if (!symmetric) {
    for (int k = 0; k < 8; k++) out.push_back(std::vector<int>(im[k], im[k] + n));
    return;
  }
  for (int k = 0; k < 8; k++) {
    bool dup = false;
    for (int j = 0; j < k && !dup; j++) {
      bool eq;
      lexLess(im[k], im[j], n, &eq);
      if (eq) dup = true;
    }
    if (!dup) out.push_back(std::vector<int>(im[k], im[k] + n));
  }
}

struct Ctx {
  int n;
  unsigned full;
  unsigned side;
  unsigned lastMask;
  int t;
  unsigned bits[12];
  std::vector<std::vector<int>>* out;
};

static void dfs(Ctx& s, int row, unsigned cols, unsigned d1, unsigned d2) {
  unsigned avail = s.full & ~(cols | d1 | d2);
  if (row == s.n - 1) {
    avail &= s.lastMask;
    if (avail) {
      s.bits[row] = avail;
      int sol[12];
      for (int i = 0; i < s.n; i++) {
        int c = 0;
        while (((s.bits[i] >> c) & 1u) == 0) c++;
        sol[i] = c;
      }
      emitOrbit(s.n, sol, *s.out);
    }
    return;
  }
  if (row < s.t || row >= s.n - s.t) avail &= ~s.side;
  while (avail) {
    unsigned b = avail & -avail;
    avail ^= b;
    s.bits[row] = b;
    dfs(s, row + 1, cols | b, ((d1 | b) << 1) & s.full, (d2 | b) >> 1);
  }
}

std::vector<std::vector<int>> solveNQueens(int n) {
  std::vector<std::vector<int>> found;
  if (n == 1) {
    found.push_back(std::vector<int>(1, 0));
    return found;
  }
  if (n < 4 || n > 12) return found;
  Ctx s;
  s.n = n;
  s.full = (1u << n) - 1;
  s.side = 1u | (1u << (n - 1));
  s.out = &found;
  for (int t = 0; t <= (n - 1) / 2; t++) {
    s.t = t;
    s.lastMask = ((1u << (n - t)) - 1) & ~((1u << t) - 1);
    unsigned b = 1u << t;
    s.bits[0] = b;
    dfs(s, 1, b, (b << 1) & s.full, b >> 1);
  }
  return found;
}