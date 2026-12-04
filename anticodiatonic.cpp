// Search for 12-tone rows in which NO stretch of k consecutive pitches is
// codiatonic, i.e. no k adjacent pitches fit inside any diatonic scale.
//
// A row with no codiatonic stretch of k has none of any longer length either,
// so each row is listed once, under the SHORTEST k at which it has no
// codiatonic stretch, for every k from 3 to 7. Every pair of pitches is
// codiatonic, so 3 is the shortest stretch that can fail; a diatonic scale has
// only 7 notes, so no stretch of 8 or more is ever codiatonic.
//
// Conventions match codiatonic.cpp:
//   - Rows are treated as loops: stretches wrap from the last pitch to the first.
//   - Rows related by transposition, inversion, retrograde or rotation, in any
//     combination, count as one row, printed in its smallest form (starting on 0).

#include <array>
#include <cstdio>
#include <vector>

using Row = std::array<int, 12>;

static const int MIN_K = 3;
static bool codiatonic[1 << 12];
static const int MAX_K = 7;

static void buildCodiatonicTable() {
    const int major[7] = {0, 2, 4, 5, 7, 9, 11};
    int scales[12];
    for (int t = 0; t < 12; ++t) {
        int m = 0;
        for (int d : major) m |= 1 << ((d + t) % 12);
        scales[t] = m;
    }
    for (int set = 0; set < (1 << 12); ++set) {
        codiatonic[set] = false;
        for (int s : scales)
            if ((set & ~s) == 0) { codiatonic[set] = true; break; }
    }
}

// Mask of the k pitches starting at position i, wrapping cyclically.
static int windowMask(const Row& r, int i, int k) {
    int m = 0;
    for (int j = 0; j < k; ++j) m |= 1 << r[(i + j) % 12];
    return m;
}

// True if none of the 12 cyclic stretches of k pitches is codiatonic.
static bool noCodiatonicStretch(const Row& r, int k) {
    for (int i = 0; i < 12; ++i)
        if (codiatonic[windowMask(r, i, k)]) return false;
    return true;
}

// Shortest k in MIN_K..MAX_K at which r has no codiatonic stretch, or 0.
static int shortestK(const Row& r) {
    for (int k = MIN_K; k <= MAX_K; ++k)
        if (noCodiatonicStretch(r, k)) return k;
    return 0;
}

// True if r is the lexicographically smallest row in its class under
// rotation x retrograde x transposition x inversion (576 transformations).
static bool isCanonical(const Row& r) {
    for (int rot = 0; rot < 12; ++rot)
        for (int dir : {1, -1})
            for (int sign : {1, -1}) {
                Row t;
                for (int j = 0; j < 12; ++j) {
                    int src = ((rot + dir * j) % 12 + 12) % 12;
                    t[j] = ((sign * (r[src] - r[rot])) % 12 + 12) % 12;
                }
                if (t < r) return false;
            }
    return true;
}

static Row row;
static int usedMask = 0;
static std::vector<Row> found[13];  // looped rows, one per class, by shortest k

static void search(int pos) {
    if (pos == 12) {
        int k = shortestK(row);
        if (k != 0 && isCanonical(row)) found[k].push_back(row);
        return;
    }
    for (int p = 0; p < 12; ++p) {
        if (usedMask & (1 << p)) continue;
        row[pos] = p;
        // Prune: every row we want has no codiatonic stretch of MAX_K, so the
        // non-wrapping stretch of MAX_K ending here must not be codiatonic.
        if (pos >= MAX_K - 1 && codiatonic[windowMask(row, pos - MAX_K + 1, MAX_K)]) continue;
        usedMask |= 1 << p;
        search(pos + 1);
        usedMask &= ~(1 << p);
    }
}

static char pc(int p) { return "0123456789TE"[p]; }

int main() {
    buildCodiatonicTable();
    row[0] = 0;
    usedMask = 1;
    search(1);

    for (int k = MIN_K; k <= MAX_K; ++k) {
        std::printf("=== Rows with no codiatonic stretch of %d consecutive pitches", k);
        if (k > MIN_K) std::printf(" (but some of %d)", k - 1);
        std::printf(" ===\n");
        for (const Row& r : found[k]) {
            for (int p : r) std::putchar(pc(p));
            std::putchar('\n');
        }
        std::printf("\n");
    }

    std::printf("=== Summary: rows where this is the shortest stretch with none codiatonic ===\n");
    for (int k = MIN_K; k <= MAX_K; ++k)
        std::printf("%d consecutive pitches: %zu row%s\n",
                    k, found[k].size(), found[k].size() == 1 ? "" : "s");
    return 0;
}
